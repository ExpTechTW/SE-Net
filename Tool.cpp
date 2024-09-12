#include "Tool.h"
#include <Arduino.h>

String computeMD5(const char *message) {
  unsigned char md5_result[16];

  String hex_result;

  mbedtls_md5_context ctx;
  mbedtls_md5_init(&ctx);
  mbedtls_md5_starts_ret(&ctx);
  mbedtls_md5_update_ret(&ctx, (const unsigned char *)message, strlen(message));
  mbedtls_md5_finish_ret(&ctx, md5_result);
  mbedtls_md5_free(&ctx);

  hex_result.reserve(32);

  for (int i = 0; i < 16; i++) {
    char hex[3];
    sprintf(hex, "%02x", md5_result[i]);
    hex_result += hex;
  }

  hex_result.toLowerCase();

  return hex_result;
}