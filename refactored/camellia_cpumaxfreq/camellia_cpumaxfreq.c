// SPDX-License-Identifier: GPL-2.0

#include <linux/cpufreq.h>
#include <linux/errno.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>

static int cpumaxfreq_show(struct seq_file *m, void *v)
{
	struct cpufreq_policy *policy;
	unsigned long max_freq_khz = 0;
	unsigned int cpu;

	for_each_possible_cpu(cpu) {
		policy = cpufreq_cpu_get(cpu);
		if (!policy)
			continue;

		max_freq_khz = max_t(unsigned long, max_freq_khz,
				     policy->cpuinfo.max_freq);
		cpufreq_cpu_put(policy);
	}

	/*
	 * Keep the legacy /proc ABI: GHz with one decimal digit, truncated to
	 * 100 MHz. max_freq_khz is expressed in kHz.
	 */
	seq_printf(m, "%lu.%01lu\n", max_freq_khz / 1000000,
		   (max_freq_khz / 100000) % 10);
	return 0;
}

static int __init camellia_cpumaxfreq_init(void)
{
	return proc_create_single("cpumaxfreq", 0444, NULL, cpumaxfreq_show) ?
		0 : -ENOMEM;
}

static void __exit camellia_cpumaxfreq_exit(void)
{
	remove_proc_entry("cpumaxfreq", NULL);
}

module_init(camellia_cpumaxfreq_init);
module_exit(camellia_cpumaxfreq_exit);

MODULE_DESCRIPTION("camellia: maximum CPU frequency proc interface");
MODULE_LICENSE("GPL");
