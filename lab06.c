#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 1024
#define LINE_SIZE 4096
#define INPUT_FILE "listings.csv"
#define HOST_OUTPUT_FILE "sorted_by_host_name.csv"
#define PRICE_OUTPUT_FILE "sorted_by_price.csv"

struct listing {
    int id;
    int host_id;
    int minimum_nights;
    int number_of_reviews;
    int calculated_host_listings_count;
    int availability_365;
    char *host_name;
    char *neighbourhood_group;
    char *neighbourhood;
    char *room_type;
    float latitude;
    float longitude;
    float price;
};

static char *next_field(char **cursor)
{
    /* Get the next comma-separated field from the current line. */
    char *field = strtok(*cursor, ",\n");
    *cursor = NULL;

    if (field == NULL) {
        return "";
    }

    return field;
}

static struct listing getfields(char *line)
{
    /* Convert one CSV row into a listing structure. */
    char *cursor = line;
    struct listing item;

    item.id = atoi(next_field(&cursor));
    item.host_id = atoi(next_field(&cursor));
    item.host_name = strdup(next_field(&cursor));
    item.neighbourhood_group = strdup(next_field(&cursor));
    item.neighbourhood = strdup(next_field(&cursor));
    item.latitude = atof(next_field(&cursor));
    item.longitude = atof(next_field(&cursor));
    item.room_type = strdup(next_field(&cursor));
    item.price = atof(next_field(&cursor));
    item.minimum_nights = atoi(next_field(&cursor));
    item.number_of_reviews = atoi(next_field(&cursor));
    item.calculated_host_listings_count = atoi(next_field(&cursor));
    item.availability_365 = atoi(next_field(&cursor));

    if (item.host_name == NULL || item.neighbourhood_group == NULL ||
        item.neighbourhood == NULL || item.room_type == NULL) {
        fprintf(stderr, "Memory allocation failed while parsing input.\n");
        exit(EXIT_FAILURE);
    }

    return item;
}

static void displayStruct(struct listing item)
{
    printf("ID : %d\n", item.id);
    printf("Host ID : %d\n", item.host_id);
    printf("Host Name : %s\n", item.host_name);
    printf("Neighbourhood Group : %s\n", item.neighbourhood_group);
    printf("Neighbourhood : %s\n", item.neighbourhood);
    printf("Latitude : %f\n", item.latitude);
    printf("Longitude : %f\n", item.longitude);
    printf("Room Type : %s\n", item.room_type);
    printf("Price : %f\n", item.price);
    printf("Minimum Nights : %d\n", item.minimum_nights);
    printf("Number of Reviews : %d\n", item.number_of_reviews);
    printf("Calculated Host Listings Count : %d\n", item.calculated_host_listings_count);
    printf("Availability_365 : %d\n\n", item.availability_365);
}

static int compare_host_name(const void *left, const void *right)
{
    /* Compare two listings by host name for qsort. */
    const struct listing *a = left;
    const struct listing *b = right;
    int result = strcmp(a->host_name, b->host_name);

    if (result != 0) {
        return result;
    }

    return a->id - b->id;
}

static int compare_price(const void *left, const void *right)
{
    /* Compare two listings by price for qsort. */
    const struct listing *a = left;
    const struct listing *b = right;

    if (a->price < b->price) {
        return -1;
    }
    if (a->price > b->price) {
        return 1;
    }

    return a->id - b->id;
}

static void write_header(FILE *file)
{
    fprintf(file, "id,host_id,host_name,neighbourhood_group,neighbourhood,");
    fprintf(file, "latitude,longitude,room_type,price,minimum_nights,");
    fprintf(file, "number_of_reviews,calculated_host_listings_count,availability_365\n");
}

static void write_listing(FILE *file, struct listing item)
{
    fprintf(file, "%d,%d,%s,%s,%s,%.8f,%.8f,%s,%.2f,%d,%d,%d,%d\n",
            item.id,
            item.host_id,
            item.host_name,
            item.neighbourhood_group,
            item.neighbourhood,
            item.latitude,
            item.longitude,
            item.room_type,
            item.price,
            item.minimum_nights,
            item.number_of_reviews,
            item.calculated_host_listings_count,
            item.availability_365);
}

static void write_file(const char *filename, struct listing *items, size_t count)
{
    /* Write all sorted listings to a CSV file. */
    size_t i;
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        fprintf(stderr, "Error opening output file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    write_header(file);
    for (i = 0; i < count; i++) {
        write_listing(file, items[i]);
    }

    fclose(file);
}

static void free_listings(struct listing *items, size_t count)
{
    /* Release memory used by duplicated string fields. */
    size_t i;

    for (i = 0; i < count; i++) {
        free(items[i].host_name);
        free(items[i].neighbourhood_group);
        free(items[i].neighbourhood);
        free(items[i].room_type);
    }
}

int main(void)
{
    /* Read the input file, sort the records, and create output files. */
    char line[LINE_SIZE];
    struct listing *items;
    size_t capacity = INITIAL_CAPACITY;
    size_t count = 0;
    size_t i;
    FILE *input = fopen(INPUT_FILE, "r");

    if (input == NULL) {
        fprintf(stderr, "Error reading input file %s\n", INPUT_FILE);
        return EXIT_FAILURE;
    }

    items = malloc(capacity * sizeof(*items));
    if (items == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        fclose(input);
        return EXIT_FAILURE;
    }

    if (fgets(line, sizeof(line), input) == NULL) {
        fprintf(stderr, "Input file is empty.\n");
        free(items);
        fclose(input);
        return EXIT_FAILURE;
    }

    while (fgets(line, sizeof(line), input) != NULL) {
        if (count == capacity) {
            struct listing *new_items;
            capacity *= 2;
            new_items = realloc(items, capacity * sizeof(*items));

            if (new_items == NULL) {
                fprintf(stderr, "Memory allocation failed while resizing array.\n");
                free_listings(items, count);
                free(items);
                fclose(input);
                return EXIT_FAILURE;
            }

            items = new_items;
        }

        items[count++] = getfields(line);
    }

    fclose(input);

    for (i = 0; i < count; i++) {
        displayStruct(items[i]);
    }

    qsort(items, count, sizeof(*items), compare_host_name);
    write_file(HOST_OUTPUT_FILE, items, count);

    qsort(items, count, sizeof(*items), compare_price);
    write_file(PRICE_OUTPUT_FILE, items, count);

    printf("Wrote %zu records to %s\n", count, HOST_OUTPUT_FILE);
    printf("Wrote %zu records to %s\n", count, PRICE_OUTPUT_FILE);

    free_listings(items, count);
    free(items);

    return EXIT_SUCCESS;
}
