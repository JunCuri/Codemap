// Fatal error: the included header does not exist.
// Records extracted before the failure must still be drained.
#include "codemap_missing_header.h"

void leaf() {}

void entry() { leaf(); }
