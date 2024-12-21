#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/sched.h>

asmlinkage long sys_hello(void) {
	printk("Hello, World!\n");
	return 0;
}

asmlinkage long sys_set_sec(int sword, int midnight, int clamp)
{
	// Check for valid arguments
	if (sword < 0 || midnight < 0 || clamp < 0)
        	return -EINVAL;

}
