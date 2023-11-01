#ifndef TOOL_H
#define TOOL_H

#include <Arduino.h>
#include <mbedtls/md5.h>

String computeMD5(const char *message);

#endif
