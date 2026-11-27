#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdarg.h>
#include <stdio.h>

#include "elcore50.h"

typedef int (*orig_ioctl_t)(int fd, unsigned long request, ...);

int ioctl(int fd, unsigned long request, ...)
{
    va_list args;
    va_start(args, request);
    void *argp = va_arg(args, void *);
    va_end(args);

    if (request == ELCORE50_IOC_CREATE_JOB) {
        struct elcore50_job *job = (struct elcore50_job *)argp;
        printf("[HOOK] ioctl(fd=%d, req=0x%lx CREATE_JOB, arg=%p)\n", fd, request, argp);
        printf("[HOOK]   stack vaddr 0x%x\n", job->stack_virtual_address);
        printf("[HOOK]   hugepages %u\n", job->hugepages);
        char *sectype[5] = {"CODE", "DATA", "DATA CONST", "LAST"};

        for (int i = 0; i < job->num_elf_sections; i++) {
            printf("[HOOK]   ELF section %3d, start 0x%x size %u, type %s\n",
                   i, job->elf_sections[i].elcore_virtual_address, job->elf_sections[i].size,
                   sectype[job->elf_sections[i].type]);
        }
    } else if (request == ELCORE50_IOC_CREATE_BUFFER) {
        struct elcore50_buf *buf = (struct elcore50_buf *)argp;
        printf("[HOOK] ioctl(fd=%d, req=0x%lx CREATE_BUFFER)\n", fd, request);
        printf("[HOOK]   p 0x%x\n", buf->p);
        printf("[HOOK]   size %u\n", buf->size);
    }

    orig_ioctl_t orig_ioctl = (orig_ioctl_t)dlsym(RTLD_NEXT, "ioctl");
    return orig_ioctl(fd, request, argp);
}
