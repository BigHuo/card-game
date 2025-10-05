//卡牌视图，负责图像渲染和点击响应

#include "CardView.h"

USING_NS_CC;

//创建CardView实例
CardView* CardView::create(CardModel* model) {
    CardView* card = new CardView();
    if (card && card->init(model)) {//初始化视图
        card->autorelease();//自动管理内存
        return card;
    }
    CC_SAFE_DELETE(card); //失败删除
    return nullptr;
}

//初始化卡牌视图
bool CardView::init(CardModel* model) {
    if (!Node::init()) return false;

    _model = model;
    assembleCard();//构建图像元素
    setPosition(model->getPosition());
    registerTouchHandler();//注册触摸事件处理器
    return true;
}

//构建卡牌图像结构
void CardView::assembleCard() {
    CardFaceType face = _model->getFace();
    CardSuitType suit = _model->getSuit();

    std::string faceStr = getFaceString(face);
    std::string suitStr = getSuitString(suit);
    std::string color = getColorPrefix(suit);

    //加载背景图
    _background = Sprite::create("cards/card_general.png");
    addChild(_background);

    //加载角数字
    std::string cornerPath = "cards/small_" + color + "_" + faceStr + ".png";
    _cornerNumber = Sprite::create(cornerPath);
    _cornerNumber->setPosition(Vec2(-50, 100));
    addChild(_cornerNumber);

    //加载中心数字
    std::string centerPath = "cards/big_" + color + "_" + faceStr + ".png";
    _centerNumber = Sprite::create(centerPath);
    _centerNumber->setPosition(Vec2(0, -20));
    addChild(_centerNumber);

    //加载花色
    std::string suitPath = "cards/" + suitStr + ".png";
    _suitIcon = Sprite::create(suitPath);
    _suitIcon->setPosition(Vec2(50, 100));
    addChild(_suitIcon);
}

//更新绑定数据模型,重建图像
void CardView::updateModel(CardModel* model) {
    _model = model;//替换 _model

    // 移除旧图层
    if (_background) _background->removeFromParent();
    if (_cornerNumber) _cornerNumber->removeFromParent();
    if (_centerNumber) _centerNumber->removeFromParent();
    if (_suitIcon) _suitIcon->removeFromParent();
    
    assembleCard();// 重新组装卡牌图像
}

//同步视图、模型位置
void CardView::updatePosition() {
    setPosition(_model->getPosition());
}

//执行动画移动卡牌到目标位置
void CardView::moveTo(const Vec2& target, float duration) {
    runAction(MoveTo::create(duration, target));
    _model->setPosition(target);
}

//获取当前绑定的卡牌数据模型
CardModel* CardView::getModel() const {
    return _model;
}

//设置卡牌点击回调函数
void CardView::setClickCallback(const std::function<void(CardView*)>& callback) {
    _clickCallback = callback;
}

//注册触摸事件监听器,实现点击交互
void CardView::registerTouchHandler() {
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    
    //判断触摸点是否在卡牌图像范围内
    listener->onTouchBegan = [=](Touch* touch, Event* event) {
        Vec2 locationInNode = this->convertToNodeSpace(touch->getLocation());
        Rect rect = _background->getBoundingBox();
        if (rect.containsPoint(locationInNode)) {
            return true;
        }
        return false;
        };

    //执行回调
    listener->onTouchEnded = [=](Touch* touch, Event* event) {
        if (_clickCallback) {
            _clickCallback(this);
        }
        };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

//将卡牌点数枚举转换为字符串
std::string CardView::getFaceString(CardFaceType face) {
    switch (face) {
    case CFT_ACE: return "A";
    case CFT_TWO: return "2";
    case CFT_THREE: return "3";
    case CFT_FOUR: return "4";
    case CFT_FIVE: return "5";
    case CFT_SIX: return "6";
    case CFT_SEVEN: return "7";
    case CFT_EIGHT: return "8";
    case CFT_NINE: return "9";
    case CFT_TEN: return "10";
    case CFT_JACK: return "J";
    case CFT_QUEEN: return "Q";
    case CFT_KING: return "K";
    default: return "X";
    }
}
//将卡牌花色枚举转换为英文字符串
std::string CardView::getSuitString(CardSuitType suit) {
    switch (suit) {
    case CST_CLUBS: return "club";
    case CST_DIAMONDS: return "diamond";
    case CST_HEARTS: return "heart";
    case CST_SPADES: return "spade";
    default: return "none";
    }
}
//根据花色判断卡牌颜色前缀
std::string CardView::getColorPrefix(CardSuitType suit) {
    switch (suit) {
    case CST_CLUBS:
    case CST_SPADES:
        return "black";
    case CST_DIAMONDS:
    case CST_HEARTS:
        return "red";
    default:
        return "black";
    }
}
