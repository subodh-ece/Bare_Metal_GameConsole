#ifndef SYSTCK_H_
#define SYSTCK_H_
#include <stdint.h>
#define SYSTICK_BASE 0xE000E010UL
typedef struct {
		volatile uint32_t CTRL;
		volatile uint32_t LOAD;
		volatile uint32_t VAL;
		volatile uint32_t CALIB;
}SysTick_RegDef_t;
#define SYSTICK ((SysTick_RegDef_t*)SYSTICK_BASE)
void SysTick_Init(void);
uint32_t SysTick_GetTicks(void);
#endif
