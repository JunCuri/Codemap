// The call in the global initializer happens outside any function
// and must not produce an edge.
int initializer() { return 397; }

int some_var = initializer();
