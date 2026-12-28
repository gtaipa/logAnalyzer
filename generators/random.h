#ifndef GENERATOR_RANDOM_H
#define GENERATOR_RANDOM_H

#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <sys/types.h>
#include <unistd.h>

static inline uint32_t generator_random_bounded(uint32_t upper_bound) {
    static uint32_t values[256];
    static size_t next_value = 256;
    static int random_fd = -1;

    if (upper_bound == 0) {
        fprintf(stderr, "Limite aleatório inválido\n");
        exit(EXIT_FAILURE);
    }

    const uint32_t threshold = (UINT32_MAX % upper_bound + 1U) % upper_bound;

    for (;;) {
        if (next_value == 256) {
            if (random_fd < 0) {
                random_fd = open("/dev/urandom", O_RDONLY);
                if (random_fd < 0) {
                    perror("open /dev/urandom");
                    exit(EXIT_FAILURE);
                }
            }

            size_t bytes_read = 0;
            while (bytes_read < sizeof(values)) {
                ssize_t result = read(random_fd, (char *)values + bytes_read,
                                      sizeof(values) - bytes_read);
                if (result < 0 && errno == EINTR) continue;
                if (result <= 0) {
                    if (result < 0) perror("read /dev/urandom");
                    else fprintf(stderr, "Fim inesperado de /dev/urandom\n");
                    exit(EXIT_FAILURE);
                }
                bytes_read += (size_t)result;
            }
            next_value = 0;
        }

        uint32_t value = values[next_value++];
        if (value >= threshold) return value % upper_bound;
    }
}

#endif
