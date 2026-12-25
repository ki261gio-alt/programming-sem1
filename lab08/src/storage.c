#include "storage.h"
#include "config.h"
#include <stdio.h>
#include <stdlib.h>

unsigned g_io_ops = 0;

static unsigned s_error_count = 0;

static int check_file_ptr(FILE *fp, const char *filename) {
    if (fp == NULL) {
        s_error_count++;
        perror(filename);
        LOG_DEBUG("Помилка відкриття '%s'. Усього помилок: %u", filename, s_error_count);
        return 0;
    }
    return 1;
}

int storage_save(const char *filename, const GnssModule *arr, size_t count) {
    FILE *file = fopen(filename, "wb");
    if (!check_file_ptr(file, filename)) {
        return -1;
    }

    size_t written = fwrite(arr, sizeof(GnssModule), count, file);
    g_io_ops++;
    LOG_DEBUG("storage_save: записано %zu з %zu елементів у %s", written, count, filename);

    fclose(file);
    return (written == count) ? 0 : -1;
}

GnssModule *storage_load(const char *filename, size_t *out_count) {
    if (out_count != NULL) {
        *out_count = 0;
    }

    FILE *file = fopen(filename, "rb");
    if (!check_file_ptr(file, filename)) {
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    if (file_size <= 0) {
        fclose(file);
        return NULL;
    }

    size_t count = (size_t)file_size / sizeof(GnssModule);
    GnssModule *arr = (GnssModule *)malloc(count * sizeof(GnssModule));
    if (arr == NULL) {
        s_error_count++;
        fclose(file);
        return NULL;
    }

    rewind(file);
    size_t read_cnt = fread(arr, sizeof(GnssModule), count, file);
    g_io_ops++;
    LOG_DEBUG("storage_load: розмір=%ld Б, прочитано %zu/%zu елементів", file_size, read_cnt, count);

    fclose(file);

    if (read_cnt != count) {
        free(arr);
        return NULL;
    }

    if (out_count != NULL) {
        *out_count = count;
    }
    return arr;
}

int storage_update(const char *filename, size_t index, const GnssModule *new_data) {
    FILE *file = fopen(filename, "rb+");
    if (!check_file_ptr(file, filename)) {
        return -1;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    size_t count = (size_t)file_size / sizeof(GnssModule);

    if (index >= count) {
        LOG_DEBUG("storage_update: індекс %zu поза межами [0..%zu)", index, count);
        fclose(file);
        return -1;
    }

    long offset = (long)(index * sizeof(GnssModule));
    fseek(file, offset, SEEK_SET);
    size_t written = fwrite(new_data, sizeof(GnssModule), 1, file);
    g_io_ops++;
    LOG_DEBUG("storage_update: індекс=%zu, зміщення=%ld Б", index, offset);

    fclose(file);
    return (written == 1) ? 0 : -1;
}