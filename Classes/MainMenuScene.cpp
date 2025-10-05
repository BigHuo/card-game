#include "MainMenuScene.h"
#include "configs/GameScene.h"
#include "controllers/GameController.h"
#include "audio/include/AudioEngine.h"
#include "ui/CocosGUI.h"

using namespace cocos2d::ui;

int bgmVolumePercent = 10;   // 背景音乐音量,初始10%
int bgmId = cocos2d::experimental::AudioEngine::play2d("how_I_love_you.mp3", true, bgmVolumePercent / 100.0f);//背景音乐ID，全局仅此一个

USING_NS_CC;

cocos2d::Size MainMenuScene::visibleSize;
cocos2d::Vec2 MainMenuScene::origin;

//编码转换，支持中文显示
std::string GBKToUTF8(const std::string& strGBK)
{
    std::string strOutUTF8 = "";
    WCHAR* str1;
    int n = MultiByteToWideChar(CP_ACP, 0, strGBK.c_str(), -1, NULL, 0);
    str1 = new WCHAR[n];
    MultiByteToWideChar(CP_ACP, 0, strGBK.c_str(), -1, str1, n);
    n = WideCharToMultiByte(CP_UTF8, 0, str1, -1, NULL, 0, NULL, NULL);
    char* str2 = new char[n];
    WideCharToMultiByte(CP_UTF8, 0, str1, -1, str2, n, NULL, NULL);
    strOutUTF8 = str2;
    delete[]str1;
    str1 = NULL;
    delete[]str2;
    str2 = NULL;
    return strOutUTF8;
}

Scene *MainMenuScene::createScene()
{
    return MainMenuScene::create();
}

//初始化主菜单场景
bool MainMenuScene::init()
{
    if (!Scene::init())
        return false;
    visibleSize = Director::getInstance()->getVisibleSize();
    origin = Director::getInstance()->getVisibleOrigin();    
    //1.背景设置
    auto bg = Sprite::create("background.jpg");
    bg->setPosition(Vec2(MainMenuScene::visibleSize.width / 2, MainMenuScene::visibleSize.height / 2));
    bg->setAnchorPoint(Vec2(0.5, 0.5));
    addChild(bg, -1);
    //2.第一关按钮
    auto btnLevel1 = MenuItemImage::create(
        "first.png",
        "first_.png", 
        [](Ref*) {
            auto scene = GameScene::createScene("levels/level.json");
            Director::getInstance()->replaceScene(scene);
        });
    //3.辅助箭头精灵
    auto arrow1 = Sprite::create("arrow1.png");
    this->addChild(arrow1);
    //4.第二关按钮
    auto btnLevel2 = MenuItemImage::create(
        "second.png",
        "second_.png",
        [](Ref *)
        {
            auto scene = GameScene::createScene("levels/level1.json");
            Director::getInstance()->replaceScene(scene);
        });
    //5.辅助箭头精灵
    auto arrow2 = Sprite::create("arrow2.png");
    this->addChild(arrow2);
    //6.辅助图片
    auto null = Sprite::create("null.png");
    this->addChild(null);

    //7.设置按钮
    auto btnSettings = MenuItemImage::create(
        "setting.png",
        "setting_.png",
        //点击回调逻辑
        [this](Ref*) {
            // 遮罩层创建视觉效果并隔绝下层事件
            auto mask = LayerColor::create(Color4B(0, 0, 0, 180));
            this->addChild(mask, 100);
            auto listener = EventListenerTouchOneByOne::create();
            listener->setSwallowTouches(true);
            listener->onTouchBegan = [](Touch*, Event*) { return true; };
            mask->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, mask);
            // 设置背景面板
            auto panel = Sprite::create("set_bac.png"); 
            panel->setPosition(Vec2(MainMenuScene::visibleSize.width / 2, MainMenuScene::visibleSize.height / 2));
            mask->addChild(panel, 101);
            // 关闭按钮
            auto btnClose = MenuItemImage::create(
                "close.png",  
                "close_.png", 
                [mask](Ref*) {
                    mask->removeFromParent();
                });
            btnClose->setPosition(Vec2(panel->getContentSize().width-75,panel->getContentSize().height-75));

            // 音量滑动条
            auto slider = Slider::create();
            slider->loadBarTexture("music1.png");       // 滑动条底图
            slider->loadSlidBallTextures("music2.png", "music3.png", ""); // 滑块图
            slider->loadProgressBarTexture("music4.png"); // 进度条图
            slider->setPercent(bgmVolumePercent); 
            slider->setPosition(Vec2(panel->getContentSize().width / 2, panel->getContentSize().height / 2));
            // 音量变化回调
            slider->addEventListener([this](Ref* sender, Slider::EventType type) {
                auto slider = dynamic_cast<Slider*>(sender);
                bgmVolumePercent = slider->getPercent();
                float volume = slider->getPercent() / 100.0f;
                cocos2d::experimental::AudioEngine::AudioEngine::setVolume(bgmId, volume);
                });
            panel->addChild(slider);

            //退出游戏按钮
            auto btnExit = MenuItemImage::create(
                "CloseNormal.png",
                "CloseSelected.png",
                [mask](Ref*) {
                    Director::getInstance()->end();
                });
            btnExit->setPosition(Vec2(panel->getContentSize().width/2, panel->getContentSize().height/2-350));

            // 菜单容器
            auto menu = Menu::create(btnClose,btnExit, nullptr);
            menu->setPosition(panel->getPosition() - panel->getContentSize() / 2); 
            mask->addChild(menu, 102);
        });

    //主菜单节点控件等统一布局
    btnLevel1->setPosition(Vec2(visibleSize.width / 2-300, visibleSize.height / 2 + 200));
    arrow1 -> setPosition(Vec2(visibleSize.width/2-300+80, visibleSize.height/2+500-80));
    btnLevel2->setPosition(Vec2(visibleSize.width / 2, visibleSize.height / 2 + 500));
    arrow2 -> setPosition(Vec2(visibleSize.width/2+300-50, visibleSize.height/2+500+80));
    null->setPosition(Vec2(visibleSize.width / 2+300, visibleSize.height / 2 + 800));
    btnSettings->setPosition(Vec2(0 + 100, 0 + 100));

    auto menu = Menu::create(btnLevel1, btnLevel2, btnSettings, nullptr);
    menu->setPosition(Vec2::ZERO);
    this->addChild(menu);

    return true;
}
