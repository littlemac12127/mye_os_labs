#include <stdint.h>
#include <stdbool.h>

#ifndef FACT_LIB_H
#define FACT_LIB_H

uint64_t MultModulo(uint64_t a, uint64_t b, uint64_t mod);

bool ConvertStringToUI64(const char *str, uint64_t *val);

#endif