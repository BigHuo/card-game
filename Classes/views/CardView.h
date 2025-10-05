#pragma once
#include "cocos2d.h"
#include "models/CardModel.h"

class CardView : public cocos2d::Node {
public:
    static CardView* create(CardModel* model);// 创建卡牌视图对象，并绑定对应数据模型

    void updateModel(CardModel* model);                                   // 更新卡牌视图绑定的数据模型（用于换牌或撤回）
    void updatePosition();                                                // 根据模型中的位置更新视图位置
    void moveTo(const cocos2d::Vec2& target, float duration);             // 将卡牌移动到目标位置
    CardModel* getModel() const;                                          // 获取当前绑定的卡牌数据模型
    void setClickCallback(const std::function<void(CardView*)>& callback);// 设置卡牌点击回调函数

private:
    bool init(CardModel* model); //绑定模型并构建图像元素
    void assembleCard();         // 构建卡牌背景、角标、花色图标等
    void registerTouchHandler(); // 注册触摸事件处理器

    std::string getFaceString(CardFaceType face);   // 获取点数字符串
    std::string getSuitString(CardSuitType suit);   // 获取花色字符串
    std::string getColorPrefix(CardSuitType suit);  // 获取颜色前缀

    CardModel* _model;// 当前绑定的数据模型

    // 卡牌图像元素
    cocos2d::Sprite* _background;  // 背景图
    cocos2d::Sprite* _cornerNumber;// 左上角小数字
    cocos2d::Sprite* _centerNumber;// 中央数字
    cocos2d::Sprite* _suitIcon;    // 花色图标

    std::function<void(CardView*)> _clickCallback;// 点击回调函数
};
