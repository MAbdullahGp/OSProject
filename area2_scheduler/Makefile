obj-m += schedinfo.o

KDIR ?= /lib/modules/$(shell uname -r)/build

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules
	gcc -Wall -O2 schedtest.c -o schedtest

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
	rm -f schedtest
