// Direct calls: entry -> leaf, entry -> middle, middle -> leaf.
void leaf() {}

void middle() { leaf(); }

void entry() { middle(); leaf(); }
