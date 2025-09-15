#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "differentarrays.h"

int mini(int a, int b) {
    return (a < b) ? a : b;
}

int maxi(int a, int b) {
    return (a > b) ? a : b;
}

void change_rhomboid_element(int rhomboid_array[], int y, int x, int val) {
    sassert(rhomboid_array != NULL, "argument to func is NULL");
    sassert(y >= 0 && y < 2 * rhomboid_radius - 1 && x >= 0 && x < 2 * mini(y, 2*rhomboid_radius-2-y) + 1,
                                                          "out of bounds in array at y = %d, x = %d", y, x);

    int count_elements = 0;
    int r = rhomboid_radius;
    if (y >= r) {
        count_elements = r * r + (y - r) * (3 * r - 2 - y);
    }
    else 
        count_elements = y * y;

    rhomboid_array[count_elements+x] = val;
}

void change_triangle_element(int arr[], int y, int x, int val) {
    sassert(arr != NULL, "argument to func is NULL");
    sassert(y >= 0 && y < triangular_layer_count && x >= 0 && x <= y,
                    "out of bounds in array at y = %d, x = %d", y, x);

    arr[y*(y+1)/2+x] = val;
}

void print_triangle(int arr[]) {
    sassert(arr != NULL, "argument to func is NULL");

    for (int i = 0; i < triangular_layer_count; i++) {
        for (int j = 0; j < i+1; j++) {
            int curr_element = arr[i*(i+1)/2+j];
            printf("%-5d ", curr_element);
        }
        putchar('\n');
    }
}

int maxn(int arr[], int n) {
    sassert(arr != NULL, "argument to func is NULL");

    int max_el = 0;
    for (int i = 0; i < n; i++) {
        max_el = maxi(max_el, arr[i]);
    }
    return max_el;
}

int minn(int arr[], int n) {
    sassert(arr != NULL, "argument to func is NULL");

    int min_el = 0xfffffff; // todo __INT32_MAX__
    for (int i = 0; i < n; i++) {
        min_el = mini(min_el, arr[i]);
    }
    return min_el;
}



void print_rhomboid(int arr[]) {
    sassert(arr != NULL, "argument to func is NULL");

    int elements_count = 0;
    int r = rhomboid_radius;
    for (int i = 0; i < 2 * r - 1; i++) {

        int row = mini(i, 2*r-2-i);
        int elements_in_row = 2 * row + 1;
        for (int k = 0; k < (2 * r - elements_in_row)*2; k++)
                putchar(' ');

        for (int j = 0; j < elements_in_row; j++) {
            printf("%-3d ", arr[elements_count+j]);
        }
        
        elements_count += elements_in_row;
        putchar('\n');
    }
}

void init_helper_array(int arr[]) {
    sassert(arr != NULL, "argument to func is NULL");

    float cx = radius - 0.5, cy = radius - 0.5;
    for (int i = 0; i < 2 * radius; i++) {
        int count = 0;

        for (int j = 0; j < 2 * radius; j++) {
            if ((cy-i)*(cy-i) + (cx-j)*(cx-j) <= radius*radius) {
                arr[i+1] = arr[i]+2*radius-2*count;
                break;
            }
            count+=1;
        }
    }
}

void change_circle_element(int el_behind_rows[], int circle_array[], int y, int x, int val) {
    sassert(el_behind_rows != NULL && circle_array != NULL, "argument to func is NULL");
    circle_array[el_behind_rows[y] + x] = val;
}

void clear_file(const char * name_file) {
    FILE *fp = fopen(name_file, "w");
    fclose(fp);
}

void print_circle(int el_behind_rows[], int circle_array[]) {
    sassert(el_behind_rows != NULL && circle_array != NULL, "argument to func is NULL");
    
    for (int i = 0; i < 2 * radius; i++) {
        int elements = el_behind_rows[i+1] - el_behind_rows[i];
        for (int j = 0; j < (2*radius - elements)/2*5; j++) {
            putchar(' ');
        }

        for (int j = 0; j < elements; j++) {
            printf("%-4d ", circle_array[el_behind_rows[i] + j]);
        }
        putchar('\n');
    }
}

int main(void) {
    printf("\e[1;1H\e[2J");
    clear_file("log.txt");

    printf("triangular array:\n");
    int num_of_elements_tri = triangular_layer_count * (triangular_layer_count + 1) / 2;
    int triangular_array[num_of_elements_tri] = {};

    for (int i = 0; i < num_of_elements_tri; i++) {
        triangular_array[i] = i*i+1;
    }//                                  arr  y  x  val
    change_triangle_element(triangular_array, 3, 3, 10);
    print_triangle(triangular_array);
    printf("min = %d\n"
           "max = %d\n", minn(triangular_array, num_of_elements_tri),
                         maxn(triangular_array, num_of_elements_tri));


    printf("rhomboid array:\n");
    int num_of_elements_rhomb = 2 * rhomboid_radius * (rhomboid_radius - 1) + 1;
    int rhomboid_array[num_of_elements_rhomb] = {};

    for (int i = 0; i < num_of_elements_rhomb; i++) {
        rhomboid_array[i] = i + 1;
    }
    change_rhomboid_element(rhomboid_array, 7, 1, 10);
    print_rhomboid(rhomboid_array);
    printf("min = %d\n"
           "max = %d\n", minn(rhomboid_array, num_of_elements_rhomb),
                         maxn(rhomboid_array, num_of_elements_rhomb));


    printf("circle array:\n");

    int el_behind_rows[2*radius+1] = {};
    init_helper_array(el_behind_rows);

    int num_of_elements_circle = el_behind_rows[2*radius];
    int circle_array[num_of_elements_circle] = {};

    for (int i = 0; i < num_of_elements_circle; i++)
        circle_array[i] = i;
    change_circle_element(el_behind_rows, circle_array, 3, 2, 10);
    print_circle(el_behind_rows, circle_array);
    printf("min = %d\n"
           "max = %d\n", minn(circle_array, num_of_elements_circle),
                         maxn(circle_array, num_of_elements_circle));
    
    return 0;
}