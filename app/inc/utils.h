#ifndef UTILS_H_
#define UTILS_H_

#include <stdint.h>

void app_error(const char *file, uint32_t line, const char *reason);

#define APP_ERROR(reason) app_error(__FILE__, __LINE__, (reason))

#endif /* UTILS_H_ */