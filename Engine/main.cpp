#include "engine_defines.h"
#include <iostream>

namespace ds {
class DS_API Application {
  public:
    void Run();
};

DS_API void Init();

DS_API void
print_funny(const char *str) {
    std::cout << str << std::endl;
}
} // namespace ds

namespace ds {}

int
main() {
    std::cout << "Nothing;\n";
    return 0;
}