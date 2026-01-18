#pragma once

#include <atomic>

namespace persistent {
    class VersionManager {
    public:
        static int getCurrentVersion();
        static int newVersion();
        static bool undo();
        static bool redo();
        static void reset();

    private:
        static int currentVersion;
        static int maxVersion;
    };

}