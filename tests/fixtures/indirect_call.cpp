// The call through func_ptr has no direct callee and must be skipped.
// Only the direct entry -> leaf call produces an edge.
void leaf() {}

void entry(void (*func_ptr)()) { func_ptr(); leaf(); }
