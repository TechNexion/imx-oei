#include timings

ifneq ($(findstring lpddr4x_multi,$(DDR_CONFIG)),)
    FLAGS += -DLPDDR4X_MULTI -DSUPPORT_MULTI_DDR
else ifneq ($(findstring lpddr5_multi,$(DDR_CONFIG)),)
    FLAGS += -DLPDDR5_MULTI  -DSUPPORT_MULTI_DDR
else ifneq ($(findstring multi,$(DDR_CONFIG)),)
    FLAGS += -DSUPPORT_MULTI_DDR
endif

ifneq ($(findstring board,$(DDR_CONFIG)),)
	FLAGS += -DBOARD_ID_SUPPORT
else
	FLAGS += -DIMX95_EDM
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
