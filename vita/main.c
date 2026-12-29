#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/io/fcntl.h>
#include <stdio.h>

unsigned int _newlib_heap_size_user = 4 * 1024 * 1024;

int main(void) {
    SceUID blocks[128];
    int n = 0;
    while (n < 128) {
        SceUID id = sceKernelAllocMemBlock("probe",
            SCE_KERNEL_MEMBLOCK_TYPE_USER_RW, 4 * 1024 * 1024, NULL);
        if (id < 0) break;
        blocks[n++] = id;
    }

    char msg[64];
    int len = snprintf(msg, sizeof(msg), "RAM asignable: %d MB\n", n * 4);
    SceUID f = sceIoOpen("ux0:data/pes13probe.log",
        SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0777);
    if (f >= 0) {
        sceIoWrite(f, msg, len);
        sceIoClose(f);
    }

    while (n > 0) sceKernelFreeMemBlock(blocks[--n]);
    sceKernelExitProcess(0);
    return 0;
}
