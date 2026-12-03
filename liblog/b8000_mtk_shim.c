/* B8000: MTK 4.4 blob 依赖的一些符号（8.1 里没有）。
 * 统一放进 liblog.so，让 libdpframework / hwcomposer.mt6589 / libGLESv2_mtk
 * 在 dlopen 时能解析到（否则 "cannot locate symbol __xlog_buf_printf"）。
 * 全部做成 no-op / 保守返回值。 */
#define MTK_EXPORT __attribute__((visibility("default")))

MTK_EXPORT int __xlog_buf_printf(const char *fmt, ...) { (void)fmt; return 0; }
MTK_EXPORT void MTKLogPrintf(const char *fmt, ...) { (void)fmt; }
MTK_EXPORT void MTKDebugDumpStack(void) { }
MTK_EXPORT void MTK_ATRACE_BEGIN(void) { }
MTK_EXPORT void MTK_ATRACE_END(void) { }
MTK_EXPORT int MTK_AUX_acquireBuffer(void) { return -1; }
MTK_EXPORT int MTK_AUX_createBufferQueue(void) { return -1; }
MTK_EXPORT int MTK_AUX_destroyBufferQueue(void) { return 0; }
MTK_EXPORT int MTK_AUX_doConversionIfNeed(void) { return 0; }
MTK_EXPORT int MTK_AUX_isMTKFormat(void) { return 0; }
MTK_EXPORT int MTK_AUX_kickConversion(void) { return 0; }
MTK_EXPORT int MTK_AUX_releaseBuffer(void) { return 0; }
MTK_EXPORT int MTK_AUX_requestBuffer(void) { return -1; }
MTK_EXPORT int MTK_AUX_setName(void) { return 0; }
MTK_EXPORT int MTKPBSize_ReportWaterMark(void) { return 0; }
MTK_EXPORT void PVRSRVCacheInvalidateMTK(void) { }

/* B8000: MTK 4.4 blob 里的 android::CallStack::update(int,int,int)（3 参数）。
 * 8.1 的 libutils 只有 2 参数版本。这里用 C 实现 + asm 别名提供旧 mangled 名，
 * 内容 no-op（这个符号只在日志路径里被调用，不影响图形）。 */
MTK_EXPORT void b8000_callstack_update3(void* self, int a, int b, int c) {
    (void)self; (void)a; (void)b; (void)c;
}
__asm__(".globl _ZN7android9CallStack6updateEiii\n"
        ".set _ZN7android9CallStack6updateEiii, b8000_callstack_update3");

/* B8000: MTK 4.4 libdpframework_os.so 依赖的 PMEM 接口（8.1 已删除）。
 * 这些只在 display  allocation 的 fallback 路径里用，做成保守 no-op：
 * 返回空句柄 / 失败即可，真正分配走 ION（libion.so 已提供 ion_*）。 */
MTK_EXPORT void* pmem_alloc_sync(int size, unsigned int align, unsigned int flags) {
    (void)size; (void)align; (void)flags; return (void*)0;
}
MTK_EXPORT int pmem_free(void* base, int size) {
    (void)base; (void)size; return 0;
}
MTK_EXPORT int pmem_get_phys(void* base, unsigned int* phys) {
    (void)base; if (phys) *phys = 0; return -1;
}

/* B8000: 4.4 libcutils 的 android_atomic_* 系列（8.1 已删除）。
 * MTK blob 只在日志/调试路径用，按 C11 语义给个最小实现。 */
MTK_EXPORT int android_atomic_acquire_cas(int old_value, int new_value,
                                          volatile int* ptr) {
    return __sync_val_compare_and_swap(ptr, old_value, new_value) != old_value;
}
MTK_EXPORT int android_atomic_acquire_load(volatile const int* ptr) {
    return __atomic_load_n(ptr, __ATOMIC_ACQUIRE);
}
MTK_EXPORT void android_atomic_release_store(int value, volatile int* ptr) {
    __atomic_store_n(ptr, value, __ATOMIC_RELEASE);
}
MTK_EXPORT int android_atomic_inc(volatile int* ptr) {
    return __atomic_add_fetch(ptr, 1, __ATOMIC_SEQ_CST);
}
MTK_EXPORT int android_atomic_dec(volatile int* ptr) {
    return __atomic_sub_fetch(ptr, 1, __ATOMIC_SEQ_CST);
}
MTK_EXPORT int android_atomic_release_cas(int old_value, int new_value,
                                          volatile int* ptr) {
    return __sync_val_compare_and_swap(ptr, old_value, new_value) != old_value;
}
MTK_EXPORT int android_atomic_add(int value, volatile int* ptr) {
    return __atomic_add_fetch(ptr, value, __ATOMIC_SEQ_CST);
}
MTK_EXPORT int android_atomic_and(int value, volatile int* ptr) {
    return __atomic_fetch_and(ptr, value, __ATOMIC_SEQ_CST);
}
MTK_EXPORT int android_atomic_or(int value, volatile int* ptr) {
    return __atomic_fetch_or(ptr, value, __ATOMIC_SEQ_CST);
}

/* B8000: libcorkscrew.so 需要的 AEE 内核接口；用户态拿不到寄存器，返回失败。 */
MTK_EXPORT int aee_try_get_word(unsigned int addr, unsigned int* value) {
    (void)addr; if (value) *value = 0; return -1;
}
