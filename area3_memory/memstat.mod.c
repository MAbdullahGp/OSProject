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
	{ 0x88db9f48, "__check_object_size" },
	{ 0x13c49cc2, "_copy_from_user" },
	{ 0x77bc13a0, "strim" },
	{ 0x8c8569cb, "kstrtoint" },
	{ 0x87a21cb3, "__ubsan_handle_out_of_bounds" },
	{ 0xf0fdf6cb, "__stack_chk_fail" },
	{ 0x370517e4, "single_open" },
	{ 0xc23be3d8, "remove_proc_entry" },
	{ 0x40c7247c, "si_meminfo" },
	{ 0xd46aca51, "seq_printf" },
	{ 0x2a5639c5, "find_get_pid" },
	{ 0xa14284dc, "get_pid_task" },
	{ 0xf0680ba0, "put_pid" },
	{ 0xc3d33459, "get_task_mm" },
	{ 0x4194e241, "seq_write" },
	{ 0xdb2af1d3, "__tracepoint_mmap_lock_start_locking" },
	{ 0x668b19a1, "down_read" },
	{ 0x5f84ea51, "__tracepoint_mmap_lock_acquire_returned" },
	{ 0x36f408a9, "mas_find" },
	{ 0xd522005c, "__tracepoint_mmap_lock_released" },
	{ 0x53b954a2, "up_read" },
	{ 0x61ceb7da, "mmput" },
	{ 0x9c5a558e, "__mmap_lock_do_trace_released" },
	{ 0xc9aa5ae, "__mmap_lock_do_trace_acquire_returned" },
	{ 0xfe4a7808, "__mmap_lock_do_trace_start_locking" },
	{ 0x4cc99f47, "__put_task_struct" },
	{ 0x296695f, "refcount_warn_saturate" },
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


MODULE_INFO(srcversion, "181F1CE8F35D8B2314F629B");
