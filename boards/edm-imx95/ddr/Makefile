
DDR_CONFIG ?= XIMX95LPD5EVK19_6400mbps_train_timing_a1

ifeq ($(DDR_CONFIG), lpddr4x_multi)
    OBJS  += $(OUT)/lpddr4x_train_timing.o
    OBJS  += $(OUT)/lpddr4x_segmented_data.o
    $(error Not support ddr type "$(DDR_CONFIG)")
else ifeq ($(DDR_CONFIG), lpddr5_multi)
    OBJS  += $(OUT)/lpddr5_train_timing.o
    OBJS  += $(OUT)/lpddr5_segmented_data.o
else
    OBJS  += $(OUT)/$(DDR_CONFIG).o
endif

VPATH += boards/edm-imx95/ddr
