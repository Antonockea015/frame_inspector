#include "Scan.hpp"

#include <algorithm>
#include <chrono>
#include <Geode/binding/LevelSettingsObject.hpp>

#include <Geode/binding/CheckpointObject.hpp>
#include <Geode/binding/FMODAudioEngine.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/binding/PlayerObject.hpp>
#include <Geode/ui/Notification.hpp>

#include "Overlay.hpp"

using namespace geode::prelude;

namespace fi {

// ============================================================
// Backend
// ============================================================

void GeodeBackend::restartFromStart() {
    selfReset = true;

    pl->m_isPracticeMode = false;
    pl->resetLevelFromStart();

    selfReset = false;

    pl->m_levelEndAnimationStarted = false;
}

bool GeodeBackend::makeCheckpoint() {
    if (!pl) {
        return false;
    }

    auto cp = pl->createCheckpoint();
