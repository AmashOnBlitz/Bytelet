#include "StdLib.h"
#include "maths/MathLibrary.h"
#include "prelude/PreludeLibrary.h"

void RegisterStdLib(NativeRegistry& registry, TypeTable& types) {
    RegisterMathLibrary(registry, types);
    RegisterPreludeLibrary(registry, types);
}
