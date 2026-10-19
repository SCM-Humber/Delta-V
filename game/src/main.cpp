#include "core/Engine.h"

int main() {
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