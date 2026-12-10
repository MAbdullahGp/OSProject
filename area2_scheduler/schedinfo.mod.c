#include <linux/module.h>
#include <linux/export-internal.h>
#include <linux/compiler.h>

MODULE_INFO(name, KBUILD_MODNAME);

__visible struct module __this_module
__section(".gnu.linkonce.this_module") = {
	.name = KBUILD_MODNAME,
	.init = init_module,
#ifdef CONFIG_MODULE_UNLOAD
	.exit = cleanup_module,
#endif
	.arch = MODULE_ARCH_INIT,
};



static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0x370517e4, "single_open" },
	{ 0xd46aca51, "seq_printf" },
	{ 0x4194e241, "seq_write" },
	{ 0x8d522714, "__rcu_read_lock" },
	{ 0xc800fbac, "init_task" },
	{ 0x2469810f, "__rcu_read_unlock" },
	{ 0xc23be3d8, "remove_proc_entry" },
	{ 0x28618139, "seq_read" },
	{ 0xbb57045, "seq_lseek" },
	{ 0xe74fb003, "single_release" },
	{ 0x5c977c72, "param_ops_int" },
	{ 0xbdfb6dbb, "__fentry__" },
	{ 0x58cac2f6, "proc_create" },
	{ 0x92997ed8, "_printk" },
	{ 0x5b8239ca, "__x86_return_thunk" },
	{ 0xa78809a8, "module_layout" },
};

MODULE_INFO(depends, "");


MODULE_INFO(srcversion, "CFC91AFB1FC9C63E464D1EF");
