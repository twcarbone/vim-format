AS = as
LD = ld
ASFLAGS = -g
LDFLAGS = 

SRCS    = $(wildcard *.s)
OBJS    = $(SRCS:.s=.o)
TARGETS = $(OBJS:.o=.out)

.PHONY: all

all: $(TARGETS)


$(TARGETS): $(OBJS)
	$(LD) $(LDFLAGS) -o $@ $<


%.o: %.s
	$(AS) $(ASFLAGS) -o $@ $<


.PHONY: clean

clean:
	rm -f $(OBJS) $(TARGETS)
