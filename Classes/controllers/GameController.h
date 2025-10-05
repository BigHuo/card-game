#pragma once

#include "cocos2d.h"
#include "models/CardModel.h"
#include "views/CardView.h"
#include "managers/TutorialManager.h"

// 卡牌来源类型（用于撤回记录）
enum class CardSourceType {
    PlayfieldColumn,  // 主牌区
    ReserveStack      // 备用牌堆
};

// 游戏模式
enum class GameMode {
    Normal,     
    Tutorial    // 教程
};

/// 玩家操作记录（用于撤回）
struct MoveRecord {
    CardModel* cardModel;             // 被操作的卡牌模型
    CardModel* prevHandModel;         // 操作前的手牌模型
    CardSourceType source;            // 卡牌来源
    cocos2d::Vec2 originalPosition;   // 卡牌原始位置
};

class GameController {
public:
    GameController(cocos2d::Layer* layer, GameMode mode = GameMode::Normal);
    void startGame(const std::string& levelPath);// 启动游戏
    cocos2d::Layer* getLayer() const { return _layer; }//获取当前控制器绑定的图层

private:
    cocos2d::Layer* _layer;                       // 当前游戏图层
    GameMode _mode;                               // 当前游戏模式
    TutorialManager* _tutorial = nullptr;         // 教程管理器
    std::vector<CardModel*> _cardModels;          // 主牌区卡牌模型
    std::vector<CardModel*> _stackModels;         // 备用牌堆卡牌模型
    std::vector<CardView*> _playfieldCards;       // 主牌区卡牌视图
    std::vector<CardView*> _reserveViews;         // 备用牌堆卡牌视图
    CardView* _handCardView = nullptr;            // 当前手牌视图
    std::vector<MoveRecord> _moveHistory;         // 玩家操作历史（用于撤回）
    bool _isAnimating = false;                    // 是否正在播放动画（防止重复点击）

    void loadLevel(const std::string& levelPath);// 加载关卡配置
    void createCardViews(); // 创建主牌区卡牌视图并建立遮挡关系
    void createStackViews(); // 创建备用牌堆和手牌视图
    void activateTopPlayfieldCards();// 激活主牌区顶层牌
    void activateTopReserveCard();// 激活备用牌堆顶层牌
    CardView* findCardView(CardModel* model);// 查找视图对象（辅助函数）
    bool isTopCard(CardModel* model);// 顶牌判断
    bool isPlayfieldCleared() const; // 通关判断
    void onGameWin();// 通关处理
};
