#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <vector>

using namespace geode::prelude;

class $modify(StartPosVerifierPlayLayer, PlayLayer) {
    void levelComplete() {
        // Geometry Dash normally refuses to verify a level while an enabled
        // Start Pos exists. Temporarily disable Start Pos objects only while
        // the game's completion/verification routine runs. Their original
        // settings are restored immediately afterwards, so the level itself
        // is not modified or saved differently.
        std::vector<std::pair<StartPosObject*, bool>> previousStates;

        for (auto object : CCArrayExt<GameObject*>(m_objects)) {
            if (!object || object->m_objectID != 31) {
                continue;
            }

            auto startPos = static_cast<StartPosObject*>(object);
            if (!startPos->m_startSettings) {
                continue;
            }

            bool wasDisabled = startPos->m_startSettings->m_disableStartPos;
            previousStates.emplace_back(startPos, wasDisabled);
            startPos->m_startSettings->m_disableStartPos = true;
        }

        PlayLayer::levelComplete();

        // Restore every Start Pos exactly as it was before completion.
        for (auto const& [startPos, wasDisabled] : previousStates) {
            if (startPos && startPos->m_startSettings) {
                startPos->m_startSettings->m_disableStartPos = wasDisabled;
            }
        }
    }
};
