
DDR_CONFIG ?= XIMX95LPD4XCPU15_4266mbps_train_timing_4GB

# LPDDR4X multi board DDR
ifneq ($(filter $(DDR_CONFIG),lpddr4x_multi_board lpddr4x_multi),)
OBJS += $(OUT)/lpddr4x_4266mbps_segmented_data.o \
        $(OUT)/lpddr4x_4266mbps_train_timing.o
else ifeq ($(DDR_CONFIG),lpddr5_multi)
# IMX95-EDM LPDDR5 multi DDR
OBJS += $(OUT)/lpddr5_train_timing.o \
        $(OUT)/lpddr5_segmented_data.o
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
