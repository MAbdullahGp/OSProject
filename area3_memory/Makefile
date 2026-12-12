obj-m += memstat.o

KDIR ?= /lib/modules/$(shell uname -r)/build

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules
	gcc -Wall -O2 memtest.c -o memtest

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
	rm -f memtest
