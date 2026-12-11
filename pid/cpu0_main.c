#include "zf_common_headfile.h"
#pragma section all "cpu0_dsram"
#include "pid.h"
#include "motor.h"



int core0_main(void)
{
    uint32 last = 0;

    clock_init();
    debug_init();
    system_delay_init();
    ips200_init(IPS200_TYPE_SPI);
    encoder_init(&M1,&M2);
    all_pid_init ();
    motor_init();

    encoder_clear_count(M1.flag);
    encoder_clear_count(M2.flag);
    pit_ms_init(CCU60_CH0, CONTROL_PERIOD_MS);

    cpu_wait_event_ready();

    while (TRUE)
    {
        if(system_getval_ms() - last > CONTROL_PERIOD_MS)
        {
            last = system_getval_ms();
            printf("%d,%d,%d,%d,%d,%d\n", (int)M2.measured, (int)M1.measured, 250,(int)M2.i_term,(int)M2.e1,(int)M2.out);
        }
    }
}

IFX_INTERRUPT(cc60_pit_ch0_isr, 0, CCU6_0_CH0_ISR_PRIORITY)
{

    interrupt_global_enable(0);
    pit_clear_flag(CCU60_CH0);

    motor_run(&M1, &M2);

}

#pragma section all restore
