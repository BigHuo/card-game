//卡牌数据模型，记录花色、点数、位置等
#include "CardModel.h"

CardModel::CardModel(CardFaceType face, CardSuitType suit, const cocos2d::Vec2& position)
    : _face(face), _suit(suit), _position(position), _visible(true) {
}

CardFaceType CardModel::getFace() const { return _face; }
CardSuitType CardModel::getSuit() const { return _suit; }
cocos2d::Vec2 CardModel::getPosition() const { return _position; }
bool CardModel::isVisible() const { return _visible; }
void CardModel::setPosition(const cocos2d::Vec2& pos) { _position = pos; }
void CardModel::setVisible(bool visible) { _visible = visible; }

// 获取卡牌点数的字符串表示
std::string CardModel::getFaceString() const {
    switch (_face) {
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

// 移除某张遮挡当前卡牌的卡牌（用于解除遮挡关系）
void CardModel::removeCovering(CardModel* blocker) {
    _coveredBy.erase(std::remove(_coveredBy.begin(), _coveredBy.end(), blocker), _coveredBy.end());
}
/// 添加某张遮挡当前卡牌的卡牌（用于撤回时恢复遮挡）
void CardModel::addCovering(CardModel* blocker) {
    _coveredBy.push_back(blocker);
}
