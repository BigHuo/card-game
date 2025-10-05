#pragma once
#include "cocos2d.h"
#include "configs/CardEnums.h"

class CardModel {
public:
    CardModel(CardFaceType face, CardSuitType suit, const cocos2d::Vec2& position);//初始化点数、花色、位置
    
    CardFaceType getFace() const;      // 获取卡牌点数
    CardSuitType getSuit() const;      // 获取卡牌花色
    cocos2d::Vec2 getPosition() const; // 获取卡牌位置
    bool isVisible() const;            // 获取卡牌可见性
    
    void setCoveredBy(CardModel* blocker) { _coveredBy.push_back(blocker); }      // 添加一个遮挡当前卡牌的卡牌（建立遮挡关系）
    const std::vector<CardModel*>& getCoveredBy() const { return _coveredBy; }    // 获取遮挡当前卡牌的其他卡牌（上方卡牌）
    void addCovers(CardModel* target) { _covers.push_back(target); }              // 添加一个被当前卡牌遮挡的卡牌（建立遮挡关系）
    const std::vector<CardModel*>& getCovers() const { return _covers; }          // 获取当前卡牌所遮挡的其他卡牌（下方卡牌）

    void setPosition(const cocos2d::Vec2& pos);// 设置卡牌位置
    void setVisible(bool visible);             // 设置卡牌是否可见
    std::string getFaceString() const;         // 获取卡牌点数的字符串表示
    void removeCovering(CardModel* blocker);   // 移除某张遮挡当前卡牌的卡牌（解除遮挡关系）
    void addCovering(CardModel* blocker);      // 添加某张遮挡当前卡牌的卡牌（用于撤回时恢复遮挡）
private:
    CardFaceType _face;        // 卡牌点数
    CardSuitType _suit;        // 卡牌花色
    cocos2d::Vec2 _position;   // 卡牌位置
    bool _visible;             // 是否可见
    std::vector<CardModel*> _coveredBy;    // 遮挡当前卡牌的卡牌列表
    std::vector<CardModel*> _covers;       // 当前卡牌遮挡的卡牌列表
};
