// Elcore-50 SDK Example

#include <fstream>
#include <vector>

#include <err.h>
#include <error.h>
#include <stdio.h>
#include <unistd.h>

#include <elcorecl/elcorecl.h>

int main(int argc, char **argv)
{
    ecl_platform_id platform_id;
    ecl_int ret = eclGetPlatformIDs(1, &platform_id, nullptr);
    if (ret != ECL_SUCCESS) errx(1, "Failed to get platform id. Error code: %d", ret);

    ecl_uint ndevs = 0;
    ret = eclGetDeviceIDs(platform_id, ECL_DEVICE_TYPE_CUSTOM, 0, nullptr, &ndevs);
    if (ret != ECL_SUCCESS) errx(1, "Failed to get device count. Error code: %d", ret);
    if (ndevs == 0) errx(1, "No available ECL_DEVICE_TYPE_CUSTOM devices");
    printf("elcore devices: %d\n", ndevs);

    ndevs = 1;
    ecl_device_id dev;
    ret = eclGetDeviceIDs(platform_id, ECL_DEVICE_TYPE_CUSTOM, ndevs, &dev, nullptr);
    if (ret != ECL_SUCCESS) errx(1, "Failed to get device id. Error code: %d", ret);

    ecl_context context;
    context = eclCreateContext(nullptr, ndevs, &dev, nullptr, nullptr, &ret);
    if (context == nullptr || ret != ECL_SUCCESS)
        errx(1, "Failed to create context. Error code: %d", ret);

    std::vector<char> elf_buffer;
    size_t elf_size;
    {
        std::string dsp_elf_file = "dsp-kernel.elf";
        std::ifstream file(dsp_elf_file, std::ios::binary | std::ios::ate);
        if (!file) errx(1, "Failed to open %s. Error code: %d", dsp_elf_file, errno);
        elf_size = file.tellg();
        file.seekg(0, std::ios::beg);
        elf_buffer.resize(elf_size);
        file.read(elf_buffer.data(), elf_size);
    }
    const unsigned char *elf = reinterpret_cast<unsigned char *>(elf_buffer.data());

    ecl_program program;
    program = eclCreateProgramWithBinary(context, ndevs, &dev, &elf_size, &elf, nullptr, &ret);
    if (program == nullptr || ret != ECL_SUCCESS)
        errx(1, "Failed to create program. Error code: %d", ret);

    /* Создаём вычислительное ядро на ElcoreCL */
    /* void test_kernel(uint32_t addr0, uint32_t addr1, uint32_t addr2, uint32_t *out) */
    ecl_kernel kernel;
    kernel = eclCreateKernel(program, "_test_kernel", &ret);
    if (kernel == nullptr || ret != ECL_SUCCESS)
        errx(1, "Failed to create kernel. Error code: %d", ret);

    const int nargs = 3;
    size_t args_size = nargs * sizeof(uint32_t);
    const int page_size = getpagesize();
    size_t size_aligned = ((args_size + page_size - 1) / page_size) * page_size;
    uint32_t *args_addr;
    posix_memalign((void **)&args_addr, page_size, size_aligned);
    ecl_mem args_mem = eclCreateBuffer(context, ECL_MEM_USE_HOST_PTR, size_aligned, args_addr, &ret);
    // ioctl: ELCORE50_IOC_CREATE_BUFFER, ELCORE50_IOC_CREATE_MAPPER
    printf("ARM: args_addr (posix_memalign): %p\n", args_addr);

    // Выделяем в XYRAM память для каждого аргумента
    size_t sizes[nargs] = {1 * 1024, 1 * 1024, 1 * 1024};
    for (int i = 0; i < nargs; i++)
        eclSetKernelArgELcoreLocalMem(kernel, i, sizes[i]);
    eclSetKernelArgELcoreMem(kernel, nargs, args_mem);

    /* Создаем очередь команд */
    ecl_command_queue command_queue;
    command_queue = eclCreateCommandQueueWithProperties(context, dev, NULL, &ret);
    if (command_queue == nullptr || ret != ECL_SUCCESS)
        errx(1, "Failed to create queue. Error code: %d", ret);

    const size_t global_work_size[1] = {1};
    ecl_event event;
    ret = eclEnqueueNDRangeKernel(command_queue, kernel, 1, nullptr, global_work_size,
                                    nullptr, 0, nullptr, &event);
    if (ret != ECL_SUCCESS) errx(1, "Failed to enqueue kernel. Error code: %d", ret);
    eclWaitForEvents(1, &event);

    eclEnqueueMapBuffer(command_queue, args_mem, ECL_TRUE, ECL_MAP_READ, 0, args_size, 0, NULL, NULL, &ret);
    if (ret != ECL_SUCCESS) errx(1, "Failed to map crc_mem. Error code: %d", ret);

    printf("DSP results: 0x%x 0x%x 0x%x\n", args_addr[0], args_addr[1], args_addr[2]);

    free(args_addr);
    eclReleaseMemObject(args_mem);
    eclReleaseCommandQueue(command_queue);
    eclReleaseKernel(kernel);
    eclReleaseProgram(program);
    eclReleaseContext(context);
    eclReleaseDevice(dev);
    return 0;
}
