// simple_zip.h - Упрощенный интерфейс для работы с ZIP архивами

#ifndef SIMPLE_ZIP_H
#define SIMPLE_ZIP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Типы ошибок
typedef enum {
    SZ_OK = 0,
    SZ_ERR_OPEN,
    SZ_ERR_READ,
    SZ_ERR_WRITE,
    SZ_ERR_MEMORY,
    SZ_ERR_INVALID_ARCHIVE,
    SZ_ERR_FILE_NOT_FOUND,
    SZ_ERR_UNSUPPORTED
} sz_error_t;

// Структура для хранения информации о файле в архиве
typedef struct {
    const char* name;
    uint64_t uncompressed_size;
    uint64_t compressed_size;
    uint32_t crc32;
    bool is_directory;
} sz_file_info_t;

// Структура для итерации по файлам в архиве
typedef struct sz_archive sz_archive_t;

// Открыть ZIP архив для чтения
sz_error_t sz_open_archive(const char* filename, sz_archive_t** archive);

// Закрыть архив и освободить ресурсы
void sz_close_archive(sz_archive_t* archive);

// Получить количество файлов в архиве
size_t sz_get_file_count(sz_archive_t* archive);

// Получить информацию о файле по индексу
sz_error_t sz_get_file_info(sz_archive_t* archive, size_t index, sz_file_info_t* info);

// Извлечь файл из архива в память
sz_error_t sz_extract_to_mem(sz_archive_t* archive, size_t index, void** data, size_t* size);

// Извлечь файл из архива на диск
sz_error_t sz_extract_to_file(sz_archive_t* archive, size_t index, const char* dest_path);

// Создать новый ZIP архив
sz_error_t sz_create_archive(const char* filename, sz_archive_t** archive);

// Добавить файл в архив из памяти
sz_error_t sz_add_file_from_mem(sz_archive_t* archive, const char* name, const void* data, size_t size);

// Добавить файл в архив с диска
sz_error_t sz_add_file_from_disk(sz_archive_t* archive, const char* name, const char* src_path);

// Добавить папку в архив
sz_error_t sz_add_directory(sz_archive_t* archive, const char* name);

// Получить текстовое описание ошибки
const char* sz_error_string(sz_error_t error);

#ifdef __cplusplus
}
#endif

#endif // SIMPLE_ZIP_H