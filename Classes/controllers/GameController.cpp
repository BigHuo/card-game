//游戏核心逻辑控制器，负责卡牌加载、交互、动画、回退、通关等
#include "GameController.h"
#include "configs/LevelConfigLoader.h"
#include "ui/CocosGUI.h"
#include <iostream>
#include "MainMenuScene.h"
#include <configs/GameScene.h>
#include "audio/include/AudioEngine.h"

using namespace cocos2d::experimental;

USING_NS_CC;

//构造函数，初始化控制器,记录当前图层和游戏模式
GameController::GameController(Layer* layer, GameMode mode)
    : _layer(layer), _mode(mode) {
}

//游戏启动流程
void GameController::startGame(const std::string& levelPath) {
    loadLevel(levelPath);//加载 JSON 配置文件，解析主牌区和备用牌区
    createCardViews();//创建卡牌视图并添加到图层
    createStackViews();//设置手牌区和备用牌堆

    //判断是否启动教程管理器
    if (_mode == GameMode::Tutorial) {
        _tutorial = new TutorialManager(this);
        _tutorial->startTutorial();
    }
}

//从 JSON 文件中读取关卡数据
void GameController::loadLevel(const std::string& levelPath) {
    _cardModels = LevelConfigLoader::loadPlayfield(levelPath);//主牌区卡牌模型
    _stackModels = LevelConfigLoader::loadStack(levelPath);   //备用牌堆卡牌模型
}

//顶牌判断
bool GameController::isTopCard(CardModel* model) {
    for (auto* blocker : model->getCoveredBy()) {
        if (blocker->isVisible()) return false;
    }
    return true;
}

//创建主牌区视图
void GameController::createCardViews() {

    //1.生成卡牌视图添加到图层
    for (auto model : _cardModels) {
        auto view = CardView::create(model);
        _layer->addChild(view);
        _playfieldCards.push_back(view);
    }

    // 2.建立遮挡关系
    for (auto* lower : _playfieldCards) {
        for (auto* upper : _playfieldCards) {
            if (upper == lower) continue;
            Vec2 up = upper->getModel()->getPosition();
            Vec2 down = lower->getModel()->getPosition();
            float verticalGap = down.y - up.y;
            float horizontalGap = std::abs(up.x - down.x);
            if (verticalGap > 0 && verticalGap < 282 && horizontalGap < 182) {
                lower->getModel()->setCoveredBy(upper->getModel());
                upper->getModel()->addCovers(lower->getModel());
            }
        }
    }
    //3.激活所有可操作的顶层卡牌
    activateTopPlayfieldCards();
}

//创建备用牌堆和手牌区
void GameController::createStackViews() {
    if (_stackModels.empty()) return;

    //1.将备用牌堆卡牌按顺序排列
    CardModel* handModel = _stackModels.back();
    _stackModels.pop_back();
    float startX = 200, y = 400, gap = 50;
    for (int i = 0; i < _stackModels.size(); ++i) {
        auto view = CardView::create(_stackModels[i]);
        view->setPosition(Vec2(startX + i * gap, y));
        _layer->addChild(view);
        _reserveViews.push_back(view);
    }

    //2.设置手牌区卡牌
    _handCardView = CardView::create(handModel);
    _handCardView->setPosition(Vec2(750, 400));
    _layer->addChild(_handCardView);

    //3.顶牌激活
    activateTopReserveCard();

    //4.添加撤回按钮
    auto backButton = ui::Button::create("back.png");
    backButton->setPosition(Vec2(980, 100));
    backButton->addClickEventListener([this](Ref*) {
        if (_moveHistory.empty()) return;
        MoveRecord last = _moveHistory.back();
        _moveHistory.pop_back();

        _handCardView->updateModel(last.prevHandModel);

        CardView* movedCardView = findCardView(last.cardModel);
        if (movedCardView) {
            movedCardView->setVisible(true);
            Vec2 handPos = _handCardView->getPosition();
            movedCardView->setPosition(handPos); // 从手牌区飞回

            _isAnimating = true;
            movedCardView->runAction(Sequence::create(
                MoveTo::create(0.5f, last.originalPosition),
                CallFunc::create([this, movedCardView, last]() {
                    movedCardView->setClickCallback(nullptr); // 清除旧回调

                    if (last.source == CardSourceType::PlayfieldColumn) {
                        // 恢复遮挡关系
                        for (auto* target : movedCardView->getModel()->getCovers()) {
                            target->addCovering(movedCardView->getModel());
                        }

                        activateTopPlayfieldCards();
                    }

                    if (last.source == CardSourceType::ReserveStack) {
                        movedCardView->setVisible(true); //  恢复可见
                        movedCardView->setPosition(last.originalPosition); //  恢复位置

                        activateTopReserveCard(); //  重新激活顶牌
                    }



                    _isAnimating = false;
                    }),
                nullptr
            ));
        }
        });
    _layer->addChild(backButton, 10);

    //5.添加返回主菜单按钮
    auto returnButton = ui::Button::create("return.png");
    returnButton->setPosition(Vec2(100, 100)); 
    returnButton->addClickEventListener([](Ref*) {
        auto menuScene = MainMenuScene::createScene();
        Director::getInstance()->replaceScene(menuScene);
        });
    _layer->addChild(returnButton, 10);

}

//激活主牌区中所有可操作的顶层卡牌
void GameController::activateTopPlayfieldCards() {
    //1.清除所有点击回调，避免旧牌仍可点击
    for (auto* card : _playfieldCards) {
        card->setClickCallback(nullptr);
    }

    //2.设置新的顶牌点击回调
    for (auto* card : _playfieldCards) {
        if (!card->isVisible()) continue;
        if (!isTopCard(card->getModel())) continue;
        card->setClickCallback([this, card](CardView* clickedCard) {
            if (_isAnimating) return;
            int playfieldValue = static_cast<int>(clickedCard->getModel()->getFace());
            int handValue = static_cast<int>(_handCardView->getModel()->getFace());
            //3.牌匹配成功
            if (std::abs(playfieldValue - handValue) == 1) {
                Vec2 targetPos = _handCardView->getPosition();
                Vec2 originalPos = clickedCard->getPosition();
                _isAnimating = true;

                clickedCard->runAction(Sequence::create(
                    MoveTo::create(0.5f, targetPos),
                    CallFunc::create([this, clickedCard, originalPos]() {
                        _moveHistory.push_back(MoveRecord{
                            clickedCard->getModel(),
                            _handCardView->getModel(),
                            CardSourceType::PlayfieldColumn,
                            originalPos
                            });

                        _handCardView->updateModel(clickedCard->getModel());
                        clickedCard->setVisible(false);
                        clickedCard->setClickCallback(nullptr);
                        for (auto* card : _playfieldCards) {
                            card->getModel()->removeCovering(clickedCard->getModel());
                        }
                        AudioEngine::play2d("yes.mp3", false, 0.3f);
                        _isAnimating = false;

                      
                        activateTopPlayfieldCards();

                        if (isPlayfieldCleared()) {
                            onGameWin();
                        }
                        }),
                    nullptr
                ));
            }
            //4.牌匹配失败
            else {
                _isAnimating = true;
                auto shake = Sequence::create(
                    CallFunc::create([this]() {
                        AudioEngine::play2d("no.mp3", false, 0.3f);
                        }),
                    RotateBy::create(0.05f, 10),
                    RotateBy::create(0.1f, -20),
                    RotateBy::create(0.1f, 20),
                    RotateBy::create(0.05f, -10),
                    CallFunc::create([this]() {
                        _isAnimating = false;
                        }),
                    nullptr
                );
                clickedCard->runAction(shake);
            }
            });
    }
}

//激活备用牌堆中最上面的一张可见卡牌
void GameController::activateTopReserveCard() {
    //1.清除所有点击回调
    for (auto* card : _reserveViews) {
        card->setClickCallback(nullptr);
    }

    //2.从后往前找第一个可见的牌
    for (int i = static_cast<int>(_reserveViews.size()) - 1; i >= 0; --i) {
        CardView* topCard = _reserveViews[i];
        if (!topCard->isVisible()) continue;
    //3.设置点击回调
        topCard->setClickCallback([this, topCard](CardView* clickedCard) {
            if (_isAnimating) return;
            Vec2 targetPos = _handCardView->getPosition();
            Vec2 originalPos = clickedCard->getPosition();
            _isAnimating = true;
            clickedCard->runAction(Sequence::create(
                MoveTo::create(0.5f, targetPos),
                CallFunc::create([this, clickedCard, originalPos]() {
                    _moveHistory.push_back(MoveRecord{
                        clickedCard->getModel(),
                        _handCardView->getModel(),
                        CardSourceType::ReserveStack,
                        originalPos
                        });
                    _handCardView->updateModel(clickedCard->getModel());
                    clickedCard->setVisible(false); 
                    clickedCard->setClickCallback(nullptr);
                    _isAnimating = false;
                    activateTopReserveCard();
                    }),
                nullptr
            ));
            });
        break; 
    }
}

//从数据对象找到视图对象，辅助撤回
CardView* GameController::findCardView(CardModel* model) {
    for (auto* view : _playfieldCards) {
        if (view->getModel() == model) return view;
    }
    for (auto* view : _reserveViews) {
        if (view->getModel() == model) return view;
    }
    return nullptr;
}

//判断主牌区是否为空
bool GameController::isPlayfieldCleared() const {
    for (auto* card : _playfieldCards) {
        if (card->isVisible()) return false;
    }
    return true;
}

//通关胜利
void GameController::onGameWin() {

    //1.添加半透明遮罩层，增加视觉效果并阻止下层事件
    auto mask = LayerColor::create(Color4B(0, 0, 0, 180));
    _layer->addChild(mask, 100);
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [](Touch*, Event*) {
        return true; 
        };
    mask->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, mask);

    //2.显示胜利面板,播放胜利音效
    auto panel = ui::ImageView::create("seccess.png");
    int width = 884;
    int height = 680;
    int pos_panel_x = MainMenuScene::visibleSize.width / 2 - width / 2;
    int pos_panel_y = MainMenuScene::visibleSize.height / 2 - height / 2;
    panel->setContentSize(Size(width, height));
    panel->setPosition(Vec2(pos_panel_x, pos_panel_y)); 
    panel->setAnchorPoint(Vec2(0, 0)); 
    _layer->addChild(panel, 101);
    panel->setScale(0.3f);           
    panel->setOpacity(0);            
    panel->runAction(Spawn::create(
        CallFunc::create([this]() {
            AudioEngine::play2d("success.mp3", false, 0.3f);
            }),
        EaseBackOut::create(ScaleTo::create(0.5f, 1.0f)),
        FadeIn::create(0.5f), 
        nullptr
    ));
    //3.丰富面板中内容
    auto title = ui::Text::create(GBKToUTF8("通关"), "fonts/Love.ttf", 150);
    title->setColor(Color3B::YELLOW);
    title->setPosition(Vec2(width/2, height-260));
    panel->addChild(title);
    auto backButton = ui::Button::create();
    backButton->setTitleText(GBKToUTF8("返回"));
    backButton->setTitleFontName("fonts/Love.ttf");
    backButton->setTitleColor(Color3B::YELLOW);
    backButton->setTitleFontSize(100);
    backButton->setPosition(Vec2(width / 2 - 200, height / 2 - 200));
    backButton->addClickEventListener([](Ref*) {
        auto scene = MainMenuScene::createScene();
        Director::getInstance()->replaceScene(scene);
        });
    panel->addChild(backButton); 
    auto nextButton = ui::Button::create();
    nextButton->setTitleText(GBKToUTF8("下一关"));
    nextButton->setTitleFontName("fonts/Love.ttf");
    nextButton->setTitleColor(Color3B::YELLOW);
    nextButton->setTitleFontSize(100);
    nextButton->setPosition(Vec2(width / 2 + 150, height / 2 - 200));
    nextButton->addClickEventListener([this,mask,panel](Ref*) {
        if (_mode == GameMode::Tutorial) {
            auto scene = GameScene::createScene("levels/level1.json");
            Director::getInstance()->replaceScene(scene);
        }
        else {
            auto tip = Sprite::create("null.png");
            tip->setPosition(Vec2(MainMenuScene::visibleSize.width / 2, MainMenuScene::visibleSize.height / 2));
            _layer->addChild(tip, 200);

            tip->runAction(Sequence::create(
                FadeIn::create(0.3f),
                DelayTime::create(2.0f),
                FadeOut::create(0.5f),
                CallFunc::create([tip]() { tip->removeFromParent(); }),
                nullptr
            ));
        }
        });
    panel->addChild(nextButton);
}

