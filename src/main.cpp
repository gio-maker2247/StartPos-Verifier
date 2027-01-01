#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

// StartPos is selected during setupHasCompleted(). The game normally marks
// every run that uses it as a test run. Clear that flag immediately AFTER
// the game has loaded the StartPos, so the player still starts at that object
// but the attempt is treated as a normal run.
class $modify(StartPosVerifierPlayLayer, PlayLayer) {
    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        if (m_startPosObject) {
            m_isTestMode = false;
        }
    }

    // Death/reset can rebuild the attempt state. Re-apply the same rule after
    // the game's reset routine without changing the selected StartPos.
    void resetLevel() {
        PlayLayer::resetLevel();

        if (m_startPosObject) {
            m_isTestMode = false;
        }
    }

    // Final safety check: the normal completion routine must see a regular run.
    void levelComplete() {
        const bool wasTestMode = m_isTestMode;

        if (m_startPosObject) {
            m_isTestMode = false;
        }

        PlayLayer::levelComplete();

        // Restore only if this layer was not using a StartPos.
        if (!m_startPosObject) {
            m_isTestMode = wasTestMode;
        }
    }
};
