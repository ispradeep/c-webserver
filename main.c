#include <stdio.h>
#include <uv.h>

int main() {
    unsigned int version = uv_version();
    const char *version_str = uv_version_string();

    printf("libuv version: %s (%u)\n", version_str, version);
    return 0;
}
