
DDR_CONFIG ?= XIMX95LPD4XCPU15_4266mbps_train_timing_4GB

ifneq ($(findstring lpddr4x_multi,$(DDR_CONFIG)),)
FLAGS += -DLPDDR4X_MULTI -DSUPPORT_MULTI_DDR
OBJS += $(OUT)/lpddr4x_multi_4266mbps_segmented_data.o $(OUT)/lpddr4x_multi_4266mbps_train_timing.o
else ifneq ($(findstring lpddr5_multi,$(DDR_CONFIG)),)
FLAGS += -DLPDDR5_MULTI -DSUPPORT_MULTI_DDR
OBJS += $(OUT)/lpddr5_multi_6400mbps_segmented_data.o $(OUT)/lpddr5_multi_6400mbps_train_timing.o
else
    DDR_CONFIG_FILE := $(ROOT_DIR)/boards/$(SOM)/ddr/$(DDR_CONFIG).c
    ifeq ($(wildcard $(DDR_CONFIG_FILE)),)
        $(error DDR configuration file not found: $(DDR_CONFIG_FILE))
    endif
    OBJS += $(OUT)/$(DDR_CONFIG).o
endif

VPATH += boards/edm-imx95/ddr
VPATH += boards/edm-imx95
VPATH += oei/ddr
