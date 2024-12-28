#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/sched.h>
#include <linux/capability.h>
#include <linux/pid.h>
#include <linux/init_task.h>

asmlinkage long sys_hello(void) {
    printk("Hello, World!\n");
    return 0;
}

asmlinkage long sys_set_sec(int sword, int midnight, int clamp) {
	struct task_struct *task = current;
	// Check for valid arguments
	if (sword < 0 || midnight < 0 || clamp < 0)
        	return -EINVAL;

	    // Check for root privileges
    	if (!capable(CAP_SYS_ADMIN)) {
        	return -EPERM;
    	}

	// Clear clearance mode befroe setting it
	task->clearance_mode = 0;
	if (sword >= 1)
        	task->clearance_mode |= 1 << 0; 
	if (midnight >= 1)
        	task->clearance_mode |= 1 << 1;  
	if (clamp >= 1)
        	task->clearance_mode |= 1 << 2;  

	return 0;
}

asmlinkage long sys_get_sec(char clr) {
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

asmlinkage long sys_check_sec(pid_t pid, char clr) {
    struct task_struct *target_task;
    struct task_struct *current_task = current;
    int mask;
    int hasClearance;

    // Determine the bit mask for the specified clearance
    switch (clr) {
    case 's': // Sword clearance (bit 0)
        mask = 1 << 0;
        break;
    case 'm': // Midnight clearance (bit 1)
        mask = 1 << 1;
        break;
    case 'c': // Clamp clearance (bit 2)
        mask = 1 << 2;
        break;
    default:
        return -EINVAL; // Invalid clearance
    }

    // Find the target process by pid
    target_task = pid_task(find_vpid(pid), PIDTYPE_PID);
    if (!target_task) {
        return -ESRCH; // Target process does not exist
    }

    // Check if the calling process has the required clearance
    if (!(current_task->clearance_mode & mask)) {
        return -EPERM; // Caller lacks required clearance
    }

    // Check if the target process has the specified clearance
    hasClearance = (target_task->clearance_mode & mask) ? 1 : 0;

    return hasClearance;
}


asmlinkage long sys_set_sec_branch(int height, char clr) {
    struct task_struct *current_task = current;
    struct task_struct *parent_task;
    int mask;
    int updated_parents = 0;

    // Validate arguments
    if (height <= 0) {
        return -EINVAL; // Invalid height
    }

    switch (clr) {
    case 's': // Sword clearance (bit 0)
        mask = 1 << 0;
        break;
    case 'm': // Midnight clearance (bit 1)
        mask = 1 << 1;
        break;
    case 'c': // Clamp clearance (bit 2)
        mask = 1 << 2;
        break;
    default:
        return -EINVAL; // Invalid clearance
    }

    // Check if the calling process has the required clearance
    if (!(current_task->clearance_mode & mask)) {
        return -EPERM; // Caller lacks required clearance
    }

    // Traverse up the parent chain
    parent_task = current_task->real_parent;
    while (height > 0) {

        if (!(parent_task->clearance_mode & mask)) {
            // Set clearance for the parent process
            parent_task->clearance_mode |= mask;
            updated_parents++; // Increment only if clearance was updated
        }

        // Move to the next parent
        parent_task = parent_task->real_parent;
        height--;
    }

    return updated_parents; // Return the number of updated parents
}
