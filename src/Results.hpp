#pragma once

#include <optional>
#include <string>
#include <vector>

#include <Geode/Geode.hpp>
#include <asp/fs/Path.hpp>

#include "core/Engine.hpp"

namespace fi {

struct LevelResults {
    std::string levelKey;
    std::string levelName;
    std::string macroName;
    double tps = 240;
    double fps = 60;
    int maxTicks = 64;
    int offset = 0;
    bool endDetected = true;
    std::vector<EventResult> events;
    int version = 2;

    double framesOf(EventResult const& e) const {
        return e.windowTicks * fps / tps;
    }

    double maxFrames() const {
        return maxTicks * fps / tps;
    }
};

struct Bucket {
    double lo = 1;
    double hi = 1e9;
    std::string label;
    cocos2d::ccColor3B color;
};

std::vector<Bucket> makeBuckets(
    double maxFrames,
    std::vector<int> const& starts
);

std::vector<int> parseBucketStarts(
    std::string const& text
);

int bucketOf(
    std::vector<Bucket> const& buckets,
    double frames,
    bool capped
);

cocos2d::ccColor3B subFrameColor();
cocos2d::ccColor3B unreliableColor();

std::string windowText(
    LevelResults const& r,
    EventResult const& e,
    bool decimals
);

std::string levelKeyFor(
    int levelID,
    std::string const& levelName
);

asp::fs::Path resultsPath(
    std::string const& levelKey
);

bool saveResults(
    LevelResults const& r,
    std::string& err
);

std::optional<LevelResults> loadResults(
    std::string const& levelKey
);

bool deleteResults(
    std::string const& levelKey
);

} // namespace fi
