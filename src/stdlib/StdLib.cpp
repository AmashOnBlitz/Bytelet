#include "StdLib.h"
#include "maths/MathLibrary.h"

void RegisterStdLib(NativeRegistry& registry, TypeTable& types) {
    RegisterMathLibrary(registry, types);
}
