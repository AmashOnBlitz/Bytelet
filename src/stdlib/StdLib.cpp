#include "StdLib.h"
#include "maths/MathLibrary.h"
#include "prelude/PreludeLibrary.h"
#include "random/RandomLibrary.h"

void RegisterStdLib(NativeRegistry& registry, TypeTable& types) {
    RegisterMathLibrary(registry, types);
    RegisterPreludeLibrary(registry, types);
    RegisterRandomLibrary(registry, types);
}
