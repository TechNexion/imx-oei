#include timings
ifeq ($(DDR_CONFIG), lpddr4x_multi)
	FLAGS += -DSUPPORT_MULTI_DDR
	FLAGS += -DLPDDR4X
else ifeq ($(DDR_CONFIG), lpddr5_multi)
	FLAGS += -DSUPPORT_MULTI_DDR
	FLAGS += -DLPDDR5
else ifeq ($(DDR_CONFIG), lpddr4x_4266mbps_train_timing_2gb)
	FLAGS += -DLPDDR4X
else ifeq ($(DDR_CONFIG), lpddr4x_4266mbps_train_timing_4gb)
	FLAGS += -DLPDDR4X
else ifeq ($(DDR_CONFIG), lpddr4x_4266mbps_train_timing_8gb)
	FLAGS += -DLPDDR4X
else
	FLAGS += -DLPDDR5
endif

include $(ROOT_DIR)/boards/$(SOM)/ddr/Makefile

ifeq ($(TEST),1)
    FLAGS += -DDDR_MEM_TEST
    OBJS  += $(OUT)/memtest.o
endif

ifeq ($(IEE),1)
    FLAGS += -DDDR_IEE
    OBJS  += $(OUT)/iee.o
endif

OBJS += \
	$(OUT)/main.o \
	$(OUT)/ddr_init.o \
	$(OUT)/ddrphy_utils.o \
	$(OUT)/helper.o

OBJS  += \
	$(OUT)/ddrphy_qb.o \
	$(OUT)/ddrphy_train.o \
	$(OUT)/ddrphy_qb_gen.o \
	$(OUT)/romapi.o

VPATH += oei/ddr

IMG += oei-$(cpu)-ddr

include $(ROOT_DIR)/oei/makefiles/gcc_cross.mak
