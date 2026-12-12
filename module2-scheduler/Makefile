obj-m += schedinfo.o

KDIR := $(HOME)/NexusOS/linux-source/linux-5.15.180

all:
	$(MAKE) -C $(KDIR) M=$(CURDIR) modules

clean:
	$(MAKE) -C $(KDIR) M=$(CURDIR) clean
