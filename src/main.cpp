
#include <Geode/Geode.hpp>
#include <Geode/modify/LevelPage.hpp>

using namespace geode::prelude;

class $modify(MainLevelUnlocker, LevelPage) {
    void onPlay(cocos2d::CCObject* sender) {

        // Main levels are numbered 1–22.
        // Stereo Madness (1) is always unlocked.

        if (m_level) {
            const int levelID = m_level->m_levelID;

            if (levelID >= 2 && levelID <= 22) {
                const bool previousLevelCompleted =
                    GameStatsManager::sharedState()
                    ->hasCompletedMainLevel(levelID - 1);

                if (!previousLevelCompleted) {
                    FLAlertLayer::create(
                        "Level Locked",
                        "Complete the previous main level at 100% to unlock this level.",
                        "OK"
                    )->show();

                    return;
                }
            }
        }

        // Allow the original game behaviour.
        LevelPage::onPlay(sender);
    }
};
