//关卡配置加载器，从 JSON 文件读取卡牌布局数据
#include "LevelConfigLoader.h"
#include "models/CardModel.h"
#include "cocos2d.h"
#include "rapidjson/document.h"
#include "rapidjson/filereadstream.h"

USING_NS_CC;
using namespace rapidjson;

// 坐标转换，设计坐标转换为屏幕坐标
Vec2 convertToScreenPosition(float designX, float designY, bool isStack) {
    auto visibleSize = Director::getInstance()->getVisibleSize();
    float scaleX = visibleSize.width / 1080.0f;
    float scaleY = visibleSize.height / 2080.0f;

    // 主牌区需要向上偏移 580
    if (!isStack) {
        designY += 580.0f;
    }

    return Vec2(designX * scaleX, designY * scaleY);//返回转换后屏幕坐标
}

//从JSON文件加载主牌区卡牌模型
std::vector<CardModel*> LevelConfigLoader::loadPlayfield(const std::string& jsonPath) {
    std::vector<CardModel*> cards;

    std::string fullPath = FileUtils::getInstance()->fullPathForFilename(jsonPath);
    FILE* fp = fopen(fullPath.c_str(), "rb");
    if (!fp) {
        CCLOG("无法打开关卡文件: %s", jsonPath.c_str());
        return cards;
    }

    char buffer[65536];
    FileReadStream is(fp, buffer, sizeof(buffer));
    Document doc;
    doc.ParseStream(is);
    fclose(fp);

    if (!doc.HasMember("Playfield") || !doc["Playfield"].IsArray()) {
        CCLOG("关卡 JSON 缺少 Playfield 数组");
        return cards;
    }

    const rapidjson::Value& playfield = doc["Playfield"];
    for (SizeType i = 0; i < playfield.Size(); ++i) {
        const rapidjson::Value& cardData = playfield[i];
        if (!cardData.IsObject()) continue;

        int face = cardData["CardFace"].GetInt();
        int suit = cardData["CardSuit"].GetInt();
        float x = cardData["Position"]["x"].GetFloat();
        float y = cardData["Position"]["y"].GetFloat();


        Vec2 position = convertToScreenPosition(x, y, false);

        auto model = new CardModel(static_cast<CardFaceType>(face),
            static_cast<CardSuitType>(suit),
            position);
        cards.push_back(model);
    }

    return cards;
}

//从JSON文件加载底牌堆卡牌模型
std::vector<CardModel*> LevelConfigLoader::loadStack(const std::string& jsonPath) {
    std::vector<CardModel*> stack;

    std::string fullPath = FileUtils::getInstance()->fullPathForFilename(jsonPath);
    FILE* fp = fopen(fullPath.c_str(), "rb");
    if (!fp) {
        CCLOG("无法打开关卡文件: %s", jsonPath.c_str());
        return stack;
    }

    char buffer[65536];
    FileReadStream is(fp, buffer, sizeof(buffer));
    Document doc;
    doc.ParseStream(is);
    fclose(fp);

    if (!doc.HasMember("Stack") || !doc["Stack"].IsArray()) {
        CCLOG("关卡 JSON 缺少 Stack 数组");
        return stack;
    }

    const rapidjson::Value& stackData = doc["Stack"];
    for (SizeType i = 0; i < stackData.Size(); ++i) {
        const rapidjson::Value& cardData = stackData[i];
        if (!cardData.IsObject()) continue;

        int face = cardData["CardFace"].GetInt();
        int suit = cardData["CardSuit"].GetInt();
        float x = cardData["Position"]["x"].GetFloat();
        float y = cardData["Position"]["y"].GetFloat();

        Vec2 position = convertToScreenPosition(x, y, true); // 堆牌区

        auto model = new CardModel(static_cast<CardFaceType>(face),
            static_cast<CardSuitType>(suit),
            position);
        stack.push_back(model);
    }

    return stack;
}
