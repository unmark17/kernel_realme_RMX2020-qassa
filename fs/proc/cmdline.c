// SPDX-License-Identifier: GPL-2.0
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/string.h>
#include <asm/setup.h>

static char new_command_line[COMMAND_LINE_SIZE];

static int cmdline_proc_show(struct seq_file *m, void *v)
{
	seq_puts(m, new_command_line);
	seq_putc(m, '\n');
	return 0;
}

static int cmdline_proc_open(struct inode *inode, struct file *file)
{
	return single_open(file, cmdline_proc_show, NULL);
}

static const struct file_operations cmdline_proc_fops = {
	.open		= cmdline_proc_open,
	.read		= seq_read,
	.llseek		= seq_lseek,
	.release	= single_release,
};

static void __init proc_cmdline_set(const char *name, const char *value)
{
	char flag_str[128];
	char *flag_pos, *flag_after;
	size_t flag_len, after_len;

	scnprintf(flag_str, sizeof(flag_str), "%s=", name);
	flag_pos = strstr(new_command_line, flag_str);
	if (flag_pos) {
		flag_after = strchr(flag_pos, ' ');
		if (!flag_after)
			flag_after = flag_pos + strlen(flag_pos);
		scnprintf(flag_str, sizeof(flag_str), "%s=%s", name, value);
		flag_len = strlen(flag_str);
		after_len = strlen(flag_after);
		if ((size_t)(flag_pos - new_command_line) + flag_len +
		    after_len + 1 <= sizeof(new_command_line)) {
			memmove(flag_pos + flag_len, flag_after, after_len + 1);
			memcpy(flag_pos, flag_str, flag_len);
		}
	}
}

static int __init proc_cmdline_init(void)
{
	strlcpy(new_command_line, saved_command_line, sizeof(new_command_line));

	/* Spoof unlocked bootloader flags in /proc/cmdline for Play Integrity */
	proc_cmdline_set("androidboot.verifiedbootstate", "green");
	proc_cmdline_set("androidboot.veritymode", "enforcing");
	proc_cmdline_set("androidboot.vbmeta.device_state", "locked");
	proc_cmdline_set("androidboot.flash.locked", "1");
	proc_cmdline_set("androidboot.warranty_bit", "0");

	proc_create("cmdline", 0, NULL, &cmdline_proc_fops);
	return 0;
}
fs_initcall(proc_cmdline_init);
