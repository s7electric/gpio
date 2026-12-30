#include <sys/mman.h>
#include <unistd.h>
#include <stdint.h>
#include <fcntl.h>

volatile uint32_t* init();
int set_output(volatile uint32_t* gpio, uint8_t pin);
int set_input(volatile uint32_t* gpio, uint8_t pin);
int set_high(volatile uint32_t* gpio, uint8_t pin);
int set_low(volatile uint32_t* gpio, uint8_t pin);

#ifdef GPIO_IMPLEMENTATION
#include <stdio.h>

volatile uint32_t* init() {
	// open gpio memory device file
	int gpio_file = open("/dev/gpiomem", O_RDWR);
	if (gpio_file < 0) {
		perror("open");
		return NULL;
	}

	// map GPIO memory to the process
	volatile uint32_t* gpio_base = (uint32_t*) mmap(NULL,
				4096,
				PROT_READ | PROT_WRITE,
				MAP_SHARED,
				gpio_file,
				0);
	if (gpio_base == MAP_FAILED) {
		perror("mmap");
		return NULL;
	}
	close(gpio_file);
	return gpio_base;
}

int set_output(volatile uint32_t* gpio_base, uint8_t pin) {
	if (pin > 27) {
		return -1;
	}
	volatile uint32_t* reg = gpio_base + (pin / 10);	// function/mode select register
	*reg = *reg | (1 << (3 * (pin % 10)));
	return 1;
}

int set_input(volatile uint32_t* gpio_base, uint8_t pin) {
	if (pin > 27) {
		return -1;
	}
	volatile uint32_t* reg = gpio_base + (pin / 10);	// function/mode select register
	*reg = *reg & ~(1 << (3 * (pin % 10)));
	return 1;
}

int set_high(volatile uint32_t* gpio_base, uint8_t pin) {
	if (pin > 27) {
		return -1;
	}
	volatile uint32_t* reg = (gpio_base + 7);		// output set register
	*reg = *reg | (1 << pin);
	return 1;
}

int set_low(volatile uint32_t* gpio_base, uint8_t pin) {
	if (pin > 27) {
		return -1;
	}
	volatile uint32_t* reg = (gpio_base + 10);		// output clear register
	*reg = *reg | (1 << pin);
	return 1;
}

#endif