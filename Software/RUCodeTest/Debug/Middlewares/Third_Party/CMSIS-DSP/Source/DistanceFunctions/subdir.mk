################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/DistanceFunctionsF16.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_boolean_distance.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_braycurtis_distance_f16.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_braycurtis_distance_f32.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_canberra_distance_f16.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_canberra_distance_f32.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f16.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f32.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f64.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f16.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f32.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f64.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_correlation_distance_f16.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_correlation_distance_f32.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f16.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f32.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f64.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dice_distance.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_distance_f32.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_init_window_q7.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_path_f32.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f16.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f32.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f64.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_hamming_distance.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jaccard_distance.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jensenshannon_distance_f16.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jensenshannon_distance_f32.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_kulsinski_distance.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_minkowski_distance_f16.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_minkowski_distance_f32.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_rogerstanimoto_distance.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_russellrao_distance.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_sokalmichener_distance.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_sokalsneath_distance.c \
../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_yule_distance.c 

OBJS += \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/DistanceFunctionsF16.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_boolean_distance.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_braycurtis_distance_f16.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_braycurtis_distance_f32.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_canberra_distance_f16.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_canberra_distance_f32.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f16.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f32.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f64.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f16.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f32.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f64.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_correlation_distance_f16.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_correlation_distance_f32.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f16.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f32.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f64.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dice_distance.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_distance_f32.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_init_window_q7.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_path_f32.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f16.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f32.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f64.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_hamming_distance.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jaccard_distance.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jensenshannon_distance_f16.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jensenshannon_distance_f32.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_kulsinski_distance.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_minkowski_distance_f16.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_minkowski_distance_f32.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_rogerstanimoto_distance.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_russellrao_distance.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_sokalmichener_distance.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_sokalsneath_distance.o \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_yule_distance.o 

C_DEPS += \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/DistanceFunctionsF16.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_boolean_distance.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_braycurtis_distance_f16.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_braycurtis_distance_f32.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_canberra_distance_f16.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_canberra_distance_f32.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f16.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f32.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f64.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f16.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f32.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f64.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_correlation_distance_f16.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_correlation_distance_f32.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f16.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f32.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f64.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dice_distance.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_distance_f32.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_init_window_q7.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_path_f32.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f16.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f32.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f64.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_hamming_distance.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jaccard_distance.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jensenshannon_distance_f16.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jensenshannon_distance_f32.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_kulsinski_distance.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_minkowski_distance_f16.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_minkowski_distance_f32.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_rogerstanimoto_distance.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_russellrao_distance.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_sokalmichener_distance.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_sokalsneath_distance.d \
./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_yule_distance.d 


# Each subdirectory must supply rules for building sources it contributes
Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/%.o Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/%.su Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/%.cyclo: ../Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/%.c Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DDISABLEFLOAT16 -DARM_MATH_CM4 -DARM_MATH_MATRIX_CHECK -DARM_MATH_LOOPUNROLL -DUSE_HAL_DRIVER -DSTM32F412Rx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../USB_DEVICE/App -I../USB_DEVICE/Target -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I../Middlewares/Third_Party/CMSIS-DSP/Include -I../Middlewares/Third_Party/CMSIS-DSP/PrivateInclude -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middlewares-2f-Third_Party-2f-CMSIS-2d-DSP-2f-Source-2f-DistanceFunctions

clean-Middlewares-2f-Third_Party-2f-CMSIS-2d-DSP-2f-Source-2f-DistanceFunctions:
	-$(RM) ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/DistanceFunctionsF16.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/DistanceFunctionsF16.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/DistanceFunctionsF16.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/DistanceFunctionsF16.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_boolean_distance.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_boolean_distance.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_boolean_distance.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_boolean_distance.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_braycurtis_distance_f16.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_braycurtis_distance_f16.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_braycurtis_distance_f16.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_braycurtis_distance_f16.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_braycurtis_distance_f32.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_braycurtis_distance_f32.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_braycurtis_distance_f32.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_braycurtis_distance_f32.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_canberra_distance_f16.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_canberra_distance_f16.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_canberra_distance_f16.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_canberra_distance_f16.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_canberra_distance_f32.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_canberra_distance_f32.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_canberra_distance_f32.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_canberra_distance_f32.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f16.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f16.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f16.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f16.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f32.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f32.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f32.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f32.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f64.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f64.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f64.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_chebyshev_distance_f64.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f16.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f16.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f16.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f16.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f32.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f32.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f32.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f32.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f64.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f64.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f64.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cityblock_distance_f64.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_correlation_distance_f16.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_correlation_distance_f16.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_correlation_distance_f16.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_correlation_distance_f16.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_correlation_distance_f32.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_correlation_distance_f32.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_correlation_distance_f32.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_correlation_distance_f32.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f16.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f16.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f16.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f16.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f32.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f32.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f32.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f32.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f64.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f64.d
	-$(RM) ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f64.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_cosine_distance_f64.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dice_distance.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dice_distance.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dice_distance.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dice_distance.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_distance_f32.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_distance_f32.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_distance_f32.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_distance_f32.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_init_window_q7.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_init_window_q7.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_init_window_q7.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_init_window_q7.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_path_f32.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_path_f32.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_path_f32.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_dtw_path_f32.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f16.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f16.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f16.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f16.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f32.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f32.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f32.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f32.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f64.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f64.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f64.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_euclidean_distance_f64.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_hamming_distance.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_hamming_distance.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_hamming_distance.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_hamming_distance.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jaccard_distance.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jaccard_distance.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jaccard_distance.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jaccard_distance.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jensenshannon_distance_f16.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jensenshannon_distance_f16.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jensenshannon_distance_f16.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jensenshannon_distance_f16.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jensenshannon_distance_f32.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jensenshannon_distance_f32.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jensenshannon_distance_f32.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_jensenshannon_distance_f32.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_kulsinski_distance.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_kulsinski_distance.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_kulsinski_distance.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_kulsinski_distance.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_minkowski_distance_f16.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_minkowski_distance_f16.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_minkowski_distance_f16.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_minkowski_distance_f16.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_minkowski_distance_f32.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_minkowski_distance_f32.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_minkowski_distance_f32.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_minkowski_distance_f32.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_rogerstanimoto_distance.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_rogerstanimoto_distance.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_rogerstanimoto_distance.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_rogerstanimoto_distance.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_russellrao_distance.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_russellrao_distance.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_russellrao_distance.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_russellrao_distance.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_sokalmichener_distance.cyclo
	-$(RM) ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_sokalmichener_distance.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_sokalmichener_distance.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_sokalmichener_distance.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_sokalsneath_distance.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_sokalsneath_distance.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_sokalsneath_distance.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_sokalsneath_distance.su ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_yule_distance.cyclo ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_yule_distance.d ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_yule_distance.o ./Middlewares/Third_Party/CMSIS-DSP/Source/DistanceFunctions/arm_yule_distance.su

.PHONY: clean-Middlewares-2f-Third_Party-2f-CMSIS-2d-DSP-2f-Source-2f-DistanceFunctions

