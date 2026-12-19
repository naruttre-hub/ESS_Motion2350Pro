#pragma once
#include <stdint.h>
enum gpio_function_t { GPIO_FUNC_SIO=5, GPIO_FUNC_PWM=4 };
void gpio_clr_mask(uint32_t mask);
void gpio_set_mask(uint32_t mask);
void gpio_set_dir_out_masked(uint32_t mask);
void gpio_set_function(unsigned int pin, gpio_function_t fn);
