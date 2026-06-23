#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <rpi_gpio.h>

#define SERVO_PIN    GPIO18
#define PWM_FREQ     50
#define PULSE_MIN_PC  2.5f
#define PULSE_MAX_PC 12.5f

float angle_to_duty(int angle)
{
    if (angle < 0)   angle = 0;
    if (angle > 180) angle = 180;
    return PULSE_MIN_PC + (angle * (PULSE_MAX_PC - PULSE_MIN_PC) / 180.0f);
}

void move_to(int pin, int angle)
{
    float duty = angle_to_duty(angle);
    printf("[SERVO] Moving to %3d deg  duty=%.2f%%\n", angle, duty);
    rpi_gpio_set_pwm_duty_cycle(pin, duty);
    delay(600);
}

int main(void)
{
    printf("[MAIN] PID=%d  TID=%d\n", getpid(), gettid());

    rpi_gpio_setup_pwm(SERVO_PIN, PWM_FREQ, GPIO_PWM_MODE_MS);
    printf("[MAIN] Servo pin=%d  freq=%d Hz\n\n", SERVO_PIN, PWM_FREQ);

    move_to(SERVO_PIN,   0);
    move_to(SERVO_PIN,  90);
    move_to(SERVO_PIN, 180);
    move_to(SERVO_PIN,  90);
    move_to(SERVO_PIN,   0);

    printf("[MAIN] Sweep done\n");

    rpi_gpio_set_pwm_duty_cycle(SERVO_PIN, 0);
    rpi_gpio_cleanup();
    return 0;
}
