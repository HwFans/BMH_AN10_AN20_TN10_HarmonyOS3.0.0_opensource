#ifndef __SOC_SPEC_INFO_H__
#define __SOC_SPEC_INFO_H__ 
#include <soc_sctrl_interface.h>
#include <soc_lpmcu_baseaddr_interface.h>
#include <soc_acpu_baseaddr_interface.h>
typedef union
{
 unsigned int value;
 struct
 {
  unsigned int reserved : 24;
  unsigned int soc_spec_info : 4;
  unsigned int magic : 4;
 } reg;
} SELF_SCTRL_SPEC_UNION;
enum soc_spec_level {
 SOC_SPEC_LEVEL1 = 0,
 SOC_SPEC_LEVEL2,
 SOC_SPEC_MAX
};
enum module_freq_level {
 FREQ_LEVEL1 = 0,
 FREQ_LEVEL2,
 FREQ_INVALID
};
struct soc_module_type {
    unsigned int cpul;
    unsigned int cpum;
    unsigned int cpub;
    unsigned int cpul3;
    unsigned int ddr;
    unsigned int camera;
 unsigned int ivp;
    unsigned int isp;
    unsigned int gpu;
    unsigned int dss;
    unsigned int audio;
    unsigned int video;
    unsigned int npu;
    unsigned int peri;
    unsigned int iomcu;
    unsigned int modem;
};
static struct soc_module_type g_soc_info[SOC_SPEC_MAX] __attribute__((__used__)) = {
 {
  .cpul = FREQ_LEVEL1,
  .cpum = FREQ_LEVEL1,
  .cpub = FREQ_LEVEL1,
  .cpul3 = FREQ_LEVEL1,
  .ddr = FREQ_LEVEL1,
  .camera = FREQ_LEVEL1,
  .ivp = FREQ_LEVEL1,
  .isp = FREQ_LEVEL1,
  .gpu = FREQ_LEVEL1,
  .dss = FREQ_LEVEL1,
  .audio = FREQ_LEVEL1,
  .video = FREQ_LEVEL1,
  .npu = FREQ_LEVEL1,
  .peri = FREQ_LEVEL1,
  .iomcu = FREQ_LEVEL1,
  .modem = FREQ_LEVEL1,
 },
 {
  .cpul = FREQ_LEVEL2,
  .cpum = FREQ_LEVEL2,
  .cpub = FREQ_LEVEL2,
  .cpul3 = FREQ_LEVEL2,
  .ddr = FREQ_LEVEL2,
  .camera = FREQ_LEVEL2,
  .ivp = FREQ_LEVEL2,
  .isp = FREQ_LEVEL2,
  .gpu = FREQ_LEVEL2,
  .dss = FREQ_LEVEL2,
  .audio = FREQ_LEVEL2,
  .video = FREQ_LEVEL2,
  .npu = FREQ_LEVEL2,
  .peri = FREQ_LEVEL2,
  .iomcu = FREQ_LEVEL2,
  .modem = FREQ_LEVEL2,
 },
};
unsigned int __attribute__((weak)) get_cmd_sepc_info(void){ return 0;}
#define SOC_SPEC_INFO_MAGIC 0xA
#define SCTRL_SPEC_INFO(core_type) \
 (*(volatile SELF_SCTRL_SPEC_UNION*)(SOC_SCTRL_SCBAKDATA12_ADDR(SOC_##core_type##_SCTRL_BASE_ADDR)))
#define get_soc_level_sctrl(core_type) \
 ((SCTRL_SPEC_INFO(core_type).reg.magic == SOC_SPEC_INFO_MAGIC) ? \
   SCTRL_SPEC_INFO(core_type).reg.soc_spec_info : SOC_SPEC_LEVEL1)
static inline unsigned int get_kernel_soc_level()
{
 if (get_cmd_sepc_info() == 6)
  return SOC_SPEC_LEVEL2;
 else
  return SOC_SPEC_LEVEL1;
}
static inline unsigned int get_lpmcu_soc_level()
{
 return get_soc_level_sctrl(LPMCU);
}
static inline unsigned int get_acpu_soc_level()
{
 return get_soc_level_sctrl(ACPU);
}
#define get_module_freq_level(phase,module_type) ({ \
 unsigned int soc_type = get_##phase##_soc_level(); \
  (soc_type < SOC_SPEC_MAX) ? g_soc_info[soc_type].module_type : FREQ_LEVEL1;})
#endif
