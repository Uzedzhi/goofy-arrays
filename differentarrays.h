#ifndef DIFFERENT_ARRAYS_H
#define DIFFERENT_ARRAYS_H

#ifndef NDEBUG
#define sassert(condition, ...) {                                                               \
                        if (!(condition)){                                                      \
                            FILE *fp = fopen("log.txt", "a");                                   \
                                                                                                \
                            fprintf(fp, "-->ERROR: in file \"%s\"\n"                            \
                                   "                  line %d", __FILE_NAME__, __LINE__);       \
                            fprintf(fp, "\n" __VA_ARGS__ );                                     \
                            putc('\n', fp);                                                     \
                            fclose(fp);                                                         \
                                                                                                \
                            fprintf(stderr, "-->ERROR: in file \"%s\"\n"                        \
                                            "             line %d", __FILE_NAME__, __LINE__);   \
                            fprintf(stderr, "\n" __VA_ARGS__ );                                 \
                            putc('\n', stderr);                                                 \
                            abort();                                                            \
                    }} // todo print function (or pretty function)
#else 
#define sassert(condition, ...) ((void)0)
#endif // sassert

const int triangular_layer_count = 10; // todo caps_lock or any other mean of saying this is const
const int rhomboid_radius = 7;
const int radius = 14;

int mini(int a, int b);
int maxi(int a, int b);
void change_rhomboid_element(int rhomboid_array[], int y, int x, int val);
void change_triangle_element(int arr[], int y, int x, int val);
void print_triangle(int arr[]);
int maxn(int arr[], int n);
int minn(int arr[], int n);
void print_rhomboid(int arr[]);
void print_circle(int el_behind_rows[], int circle_array[]);
void change_circle_element(int el_behind_rows[], int circle_array[], int y, int x, int val);
void init_helper_array(int arr[]);

#endif // DIRRERENT_ARRAYS_H 