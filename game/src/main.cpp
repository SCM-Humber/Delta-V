#include "core/Engine.h"

int main() {
    // Change the current working directory to the executable directory.
    // This fixes asset location mismatches when building across platforms/build systems.
    ChangeDirectory(GetApplicationDirectory());

    // If running inside a macOS .app bundle, shift from Contents/MacOS to Contents/Resources
    #if defined(__APPLE__)
        if (DirectoryExists("../Resources/game/assets")) {
            ChangeDirectory("../Resources");
        }
    #endif

    // Construct the engine.
    Engine engine;

    // Since checking if engine.Initialize() is true has to call the function, this calls
    // both Initialize() and, assuming it didn't return false for some reason, Run().
    // Convenient!
    if (engine.Initialize()) {
        engine.Run();
    }

    // If/when we eventually break out of Run(), call Shutdown().
    engine.Shutdown();

    // This is the end. My only friend, the end.
    return 0;
}