#include <stdio.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdint.h>
#include <fcntl.h>

int main() {
	// open gpio memory device file
	int gpio_file = open("/dev/gpiomem", O_RDWR);
	if (gpio_file < 0) {
		perror("open");
		return 1;
	}

	// map GPIO memory to the process
	volatile uint32_t* gpio_ptr = (uint32_t*) mmap(NULL,
				4096,
				PROT_READ | PROT_WRITE,
				MAP_SHARED,
				gpio_file,
				0);
	if (gpio_ptr == MAP_FAILED) {
		perror("mmap");
		return 1;
	}
	close(gpio_file);

	// gpio_ptr directly references hardware
	volatile uint32_t* gpfsel0	= gpio_ptr + 0;		// function/mode select register
	volatile uint32_t* gpfsel2	= gpio_ptr + 2;		// function/mode select register
	volatile uint32_t* gpset0	= gpio_ptr + 7;		// output set register
	volatile uint32_t* gpclr0	= gpio_ptr + 10;	// output clear register

	// set gpio26 to output mode
	*gpfsel2 = *gpfsel2 | (1 << (3 * 6));
	// set gpio26 high
	*gpset0 = 1 << 26;
	// wait
	sleep(5);
	// set gpio26 low
	*gpclr0 = 1 << 26;
	// set gpio26 back to input mode
	*gpfsel2 = *gpfsel2 ^ (1 << (3 * 6));
	
	return 0;
}
