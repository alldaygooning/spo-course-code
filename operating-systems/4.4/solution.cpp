 
int atomic_fetch_add(atomic_int *x, int arg)
{
    int old_val;
    do {
        old_val = load_linked(x);
    } while (!store_conditional(x, old_val + arg));
    return old_val;
}

bool atomic_compare_exchange(atomic_int *x, int *expected_value, int new_value)
{
    int old_val;
    do {
        old_val = load_linked(x);
        if (old_val != *expected_value) {
            *expected_value = old_val;
            return false;
        }
    } while (!store_conditional(x, new_value));
    return true;
}
