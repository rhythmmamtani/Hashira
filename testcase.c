#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_JSON 65536
#define MAX_ROOTS 256

typedef struct {
    int index;
    long long value;
} Root;

// Compare function for sorting by index
int cmp_root(const void *a, const void *b) {
    return ((Root *)a)->index - ((Root *)b)->index;
}

// Convert string in given base to long long
long long str_to_ll(const char *str, int base) {
    long long result = 0;
    while (*str) {
        char c = *str++;
        int digit;
        if (c >= '0' && c <= '9') digit = c - '0';
        else if (c >= 'a' && c <= 'z') digit = c - 'a' + 10;
        else if (c >= 'A' && c <= 'Z') digit = c - 'A' + 10;
        else continue;
        result = result * base + digit;
    }
    return result;
}

int main() {
    FILE *file = fopen("testcase.json", "r");
    if (!file) {
        perror("Failed to open testcase.json");
        return 1;
    }

    char json[MAX_JSON];
    size_t len = fread(json, 1, sizeof(json) - 1, file);
    fclose(file);
    json[len] = '\0';

    char *ptr;
    int n = 0, k = 0;
    Root roots[MAX_ROOTS];
    int root_count = 0;

    // Extract n and k
    ptr = strstr(json, "\"n\"");
    if (ptr) sscanf(ptr, "\"n\": %d", &n);
    ptr = strstr(json, "\"k\"");
    if (ptr) sscanf(ptr, "\"k\": %d", &k);

    // Extract each root
    ptr = json;
    while ((ptr = strstr(ptr, "\"base\""))) {
        int base;
        char value_str[1024];
        int index = -1;

        // Find index by scanning backwards to the nearest quote
        char *idx_ptr = ptr;
        while (idx_ptr > json && *idx_ptr != '\"') idx_ptr--;
        if (*idx_ptr == '\"') {
            // Move to start of number
            char *start = idx_ptr + 1;
            while (start > json && *(start - 1) != '\"') start--;
            sscanf(start, "%d", &index);
        }

        // Parse base and value
        sscanf(ptr, "\"base\": \"%d\"", &base);
        char *val_ptr = strstr(ptr, "\"value\"");
        if (val_ptr) sscanf(val_ptr, "\"value\": \"%1023[^\"]\"", value_str);

        // Store as integer
        roots[root_count].index = index;
        roots[root_count].value = str_to_ll(value_str, base);
        root_count++;

        ptr++;
    }

    // Sort roots by index
    qsort(roots, root_count, sizeof(Root), cmp_root);

    // Polynomial coefficients
    long long coeff[MAX_ROOTS] = {0};
    coeff[0] = 1;
    int degree = 0;

    // Expand polynomial using first k roots
    for (int i = 0; i < k; i++) {
        long long root = roots[i].value;
        degree++;
        for (int j = degree; j > 0; j--) {
            coeff[j] -= root * coeff[j - 1];
        }
    }

    // Print polynomial
    printf("Output for TestCase\n");
    for (int i = degree; i >= 0; i--) {
        if (coeff[i] == 0) continue;
        if (i == degree) {
            printf("%lld", coeff[i]);
        } else {
            if (coeff[i] >= 0) printf(" + ");
            else printf(" - ");
            long long absval = coeff[i] >= 0 ? coeff[i] : -coeff[i];
            printf("%lld", absval);
        }
        if (i > 0) printf("x^%d", i);
    }
    printf("\n");

    // Print wrong data set points
    printf("Wrong Data Set Points for Test Case: ");
    int first = 1;
    for (int i = k; i < root_count; i++) {
        if (!first) printf(", ");
        printf("%d", roots[i].index);
        first = 0;
    }
    if (first) printf("None");
    printf("\n");

    return 0;
}
