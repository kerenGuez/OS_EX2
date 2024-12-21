#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/sched.h>
#include <linux/capability.h>

asmlinkage long sys_hello(void) {
	printk("Hello, World!\n");
	return 0;
}

asmlinkage long sys_set_sec(int sword, int midnight, int clamp)
{
	struct task_struct *task = current;
	// Check for valid arguments
	if (sword < 0 || midnight < 0 || clamp < 0)
        	return -EINVAL;

	// Check for root privileges
    	if (!capable(CAP_SYS_ADMIN)) {
        	return -EPERM;
    	}

	if (sword >= 1)
        	task->clearance_mode |= 1 << 0; 
	if (midnight >= 1)
        	task->clearance_mode |= 1 << 1;  
	if (clamp >= 1)
        	task->clearance_mode |= 1 << 2;  

	// For Debug purposes
	printk("Clearance: %d\n", task->clearance_mode);
	return 0;
}

asmlinkage long sys_get_sec(char clr)
{
    struct task_struct *task = current;
    int hasClearance;

    switch (clr) {
    case 's':
        // bit 0 => Sword
        hasClearance = (task->clearance_mode & (1 << 0)) ? 1 : 0;
        break;
    case 'm':
        // bit 1 => Midnight
        hasClearance = (task->clearance_mode & (1 << 1)) ? 1 : 0;
        break;
    case 'c':
        // bit 2 => Clamp
        hasClearance = (task->clearance_mode & (1 << 2)) ? 1 : 0;
        break;
    default:
        return -EINVAL;  // Invalid clearance
    }

    return hasClearance;
}

