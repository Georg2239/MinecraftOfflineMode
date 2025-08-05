/* simple_compression.h */
#ifndef SIMPLE_COMPRESSION_H
#define SIMPLE_COMPRESSION_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    SC_STATUS_OK,
    SC_STATUS_ERROR,
    SC_STATUS_NEEDS_MORE_INPUT,
    SC_STATUS_HAS_MORE_OUTPUT
} sc_status;

typedef struct {
    void *internal_state;
} sc_compressor;

/* Инициализация компрессора */
sc_status sc_deflate_init(sc_compressor *c, int level);

/* Сжатие данных */
sc_status sc_deflate(sc_compressor *c, 
                    const unsigned char *input, size_t *input_size,
                    unsigned char *output, size_t *output_size,
                    int flush);

/* Завершение сжатия */
sc_status sc_deflate_end(sc_compressor *c);

/* Простой интерфейс для сжатия */
sc_status sc_compress(unsigned char *dest, size_t *dest_len,
                     const unsigned char *source, size_t source_len);

/* Простой интерфейс для распаковки */
sc_status sc_uncompress(unsigned char *dest, size_t *dest_len,
                       const unsigned char *source, size_t source_len);

#ifdef __cplusplus
}
#endif

#endif /* SIMPLE_COMPRESSION_H */