obj-m += group_dev.o

KDIR ?= /lib/modules/$(shell uname -r)/build

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules
	gcc -Wall -O2 devtest.c -o devtest

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
	rm -f devtest
