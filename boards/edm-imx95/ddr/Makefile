
DDR_CONFIG ?= XIMX95LPD4XCPU15_4000mbps_train_timing_4GB


ifeq ($(DDR_CONFIG),mesos_lpddr4x_multi)
# MESOS-IMX95 LPDDR4X multi DDR
OBJS += $(OUT)/mesos_lpddr4_train_timing_data.o \
        $(OUT)/mesos_lpddr4_segmented_data.o
else ifeq ($(DDR_CONFIG),lpddr4x_multi)
# IMX95-EDM LPDDR4X multi DDR
OBJS += $(OUT)/lpddr4x_train_timing.o \
        $(OUT)/lpddr4x_segmented_data.o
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
