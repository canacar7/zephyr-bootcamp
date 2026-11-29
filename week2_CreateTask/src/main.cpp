#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

#define LED_STACK_SIZE      1024
#define CONSOLE_STACK_SIZE  1024

#define LED_PRIORITY 7
#define CONSOLE_PRIORITY 8

#define LED_PERIOD_MS 500
#define CONSOLE_PERIOD_MS 1000

static const struct gpio_dt_spec led = 
			GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

K_THREAD_STACK_DEFINE(led_stack, LED_STACK_SIZE);
static struct k_thread led_thread_tcb;

K_THREAD_STACK_DEFINE(console_stack, CONSOLE_STACK_SIZE);
static struct k_thread console_thread_tcb;

static void led_task(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	bool on = false;            

	while (1)                  
	{
		on = !on;

		int ret = gpio_pin_set_dt(&led, on);   
		if (ret < 0)
		{
			printk("LED yazilamadi: %d\n", ret);
			return;                
		}
		const char *name = k_thread_name_get(k_current_get());
		printk("[%s] uptime: %lld ms\n", name, k_uptime_get());
		k_msleep(LED_PERIOD_MS);    
	}
}

static void console_task(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	while (1)
	{
		const char *name = k_thread_name_get(k_current_get());
		printk("[%s] uptime: %lld ms\n", name, k_uptime_get());
		k_msleep(CONSOLE_PERIOD_MS);
	}
}


int main(void)
{
	if(!gpio_is_ready_dt(&led))
	{
		printk("GPIO NOK\n");
		return 0;
	}

	int ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
	if(ret < 0)
	{
		printk("LED NOK %d\n", ret);
		return 0;
	}

	k_tid_t mTidLed  =  k_thread_create(&led_thread_tcb, 
											led_stack,
											K_THREAD_STACK_SIZEOF(led_stack), 
											led_task,
											NULL, NULL, NULL, 
											LED_PRIORITY,
				   						 	0,
											K_NO_WAIT);

	k_thread_name_set(mTidLed, "ledTh");

	k_tid_t mTidConsole =  k_thread_create(&console_thread_tcb, 
											console_stack,
											K_THREAD_STACK_SIZEOF(console_stack), 
											console_task,
											NULL, NULL, NULL, 
											CONSOLE_PRIORITY,
				   						 	0,
											K_NO_WAIT);
											
	k_thread_name_set(mTidConsole, "consoleTh");

	return 0;
}
