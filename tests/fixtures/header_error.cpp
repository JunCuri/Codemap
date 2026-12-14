// The error lives in an included header, not in this file.
#include "include/broken.h"

void leaf() {}

void entry() { leaf(); }
