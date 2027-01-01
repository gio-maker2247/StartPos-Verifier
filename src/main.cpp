#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

// A selected Start Position makes PlayLayer mark the run as a test run.
// The game then refuses to set the level's verified flag on completion.
// Keep the Start Position active for the entire attempt, but temporarily
// clear only that test-run flag while the normal completion routine executes.
class $modify(StartPosVerifierPlayLayer, PlayLayer) {
    void levelComplete() {
        const bool wasTestMode = m_isTestMode;

        if (wasTestMode) {
            m_isTestMode = false;
        }

        PlayLayer::levelComplete();

        // Restore the runtime state after the game has processed completion.
        m_isTestMode = wasTestMode;
    }
};
