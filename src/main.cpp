#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/modify/GameStatsManager.hpp>

using namespace geode::prelude;

class $modify(PauseLayerHook, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto placeholder = CCLayerColor::create(
            ccColor4B{255, 0, 0, 255},
            20.f,
            20.f
        );
        if (!placeholder) {
            log::warn("Dynamic Icon: failed to create pause-menu placeholder");
            return;
        }

        placeholder->setAnchorPoint({0.5f, 0.5f});
        placeholder->setPosition({
            winSize.width - 36.f,
            winSize.height / 2.f - 30.f
        });
        placeholder->setID("dynamic-icon-placeholder");

        addChild(placeholder, 100);
    }
};

class $modify(GameManagerHook, GameManager) {
    bool isIconUnlocked(int iconID, IconType iconType) {
        return true;
    }

    bool isColorUnlocked(int colorID, UnlockType unlockType) {
        return true;
    }
};

class $modify(GameStatsManagerHook, GameStatsManager) {
    bool isItemUnlocked(UnlockType unlockType, int itemID) {
        if (unlockType == UnlockType::GJItem && itemID == 17) {
            return true;
        }

        return GameStatsManager::isItemUnlocked(unlockType, itemID);
    }
};
