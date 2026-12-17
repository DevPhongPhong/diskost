#include "diskost/diskost.h"
#include "diskost/version.h"

#include <stdio.h>
#include <string.h>

int main(void) {
    const char *version = diskost_version();

    if (version == NULL || version[0] == '\0') {
        fprintf(stderr, "diskost_version returned an empty string\n");
        return 1;
    }

    if (strcmp(version, DISKOST_VERSION_STRING) != 0) {
        fprintf(stderr, "expected %s, got %s\n", DISKOST_VERSION_STRING, version);
        return 1;
    }

    return 0;
}
