#ifndef _FCPU_SLA_B3P8_H_
#define _FCPU_SLA_B3P8_H_

#include <stdint.h>

#ifndef _UINT_ALIASES_
#define _UINT_ALIASES_

typedef uint8_t  byte;
typedef uint16_t word;
typedef uint32_t dword;
typedef uint64_t qword;

#endif

#ifdef FCPU_NAME
  #undef FCPU_NAME
#endif
#define FCPU_NAME "SLA-B3P8"

#ifdef FCPU_CLOCK_SPEED
  #undef FCPU_CLOCK_SPEED
#endif
#define FCPU_CLOCK_SPEED 3800

typedef enum {
    OP_INC   = 0x0,
    OP_DEC   = 0x1,
    OP_LDA_I = 0x2,
    OP_LDA_Z = 0x3,
    OP_STA   = 0x4,
    OP_JMP   = 0x5,
    OP_BEQ   = 0x6,
    OP_BNE   = 0x7,
    OP_ADD_I = 0x8,
    OP_ADD_Z = 0x9,
    OP_SUB_I = 0xa,
    OP_SUB_Z = 0xb,
    OP_ORA_I = 0xc,
    OP_ORA_Z = 0xd,
    OP_AND_I = 0xe,
    OP_AND_Z = 0xf,
} fcpu_isa;

#ifdef __cplusplus
extern "C" {
#endif

extern void sla_b3p8_reset();
extern byte sla_b3p8_step();

#ifdef __cplusplus
}
#endif

#ifndef FCPU_NO_ALIASES
  #define fcpu_reset() sla_b3p8_reset()
  #define fcpu_step() sla_b3p8_step()
#endif

#if defined(FCPU_IMPLEMENTATION) || defined(VGLIN_IMPLEMENTATION)
#define FCPU_IMPLEMENTATION_INCLUDED (1)

#ifndef _VGLINS_MEMORY_MAP_H_
  #error "no memory map given"
#endif

typedef struct {
    byte pc;
    byte flags;
    struct {
        byte a;
    } reg;
} sla_b3p8_state;

#ifdef _fcpu
  #undef _fcpu
#endif

#define _fcpu _sla_b3p8
static sla_b3p8_state _fcpu = {0};

void sla_b3p8_reset() {
    _fcpu.pc = 0;
    _fcpu.flags = 0;
    _fcpu.reg.a = 0;
}

byte sla_b3p8_step() {
    switch (vmm_read(_fcpu.pc++)) {
        case OP_INC:
            _fcpu.flags = (++_fcpu.reg.a) == 0;
            return 2;
        case OP_DEC:
            _fcpu.flags = (--_fcpu.reg.a) == 0;
            return 2;
        case OP_LDA_I:
            _fcpu.flags = (_fcpu.reg.a = vmm_read(_fcpu.pc++)) == 0;
            return 2;
        case OP_LDA_Z:
            _fcpu.flags = (_fcpu.reg.a = vmm_read(vmm_read(_fcpu.pc++))) == 0;
            return 3;
        case OP_STA:
            vmm_write(vmm_read(_fcpu.pc++), _fcpu.reg.a);
            return 3;
        case OP_JMP:
            _fcpu.pc = vmm_read(_fcpu.pc++);
            return 2;
        case OP_BEQ:
            if (_fcpu.flags) {
                _fcpu.pc += (int8_t)vmm_read(_fcpu.pc++);
                return 3;
            } else {
                _fcpu.pc++;
                return 2;
            }
        case OP_BNE:
            if (!_fcpu.flags) {
                _fcpu.pc += (int8_t)vmm_read(_fcpu.pc++);
                return 3;
            } else {
                _fcpu.pc++;
                return 2;
            }
        case OP_ADD_I:
            _fcpu.flags = (_fcpu.reg.a += vmm_read(_fcpu.pc++)) == 0;
            return 2;
        case OP_ADD_Z:
            _fcpu.flags = (_fcpu.reg.a += vmm_read(vmm_read(_fcpu.pc++))) == 0;
            return 3;
        case OP_SUB_I:
            _fcpu.flags = (_fcpu.reg.a -= vmm_read(_fcpu.pc++)) == 0;
            return 2;
        case OP_SUB_Z:
            _fcpu.flags = (_fcpu.reg.a -= vmm_read(vmm_read(_fcpu.pc++))) == 0;
            return 3;
        case OP_ORA_I:
            _fcpu.flags = (_fcpu.reg.a |= vmm_read(_fcpu.pc++)) == 0;
            return 2;
        case OP_ORA_Z:
            _fcpu.flags = (_fcpu.reg.a |= vmm_read(vmm_read(_fcpu.pc++))) == 0;
            return 3;
        case OP_AND_I:
            _fcpu.flags = (_fcpu.reg.a &= vmm_read(_fcpu.pc++)) == 0;
            return 2;
        case OP_AND_Z:
            _fcpu.flags = (_fcpu.reg.a &= vmm_read(vmm_read(_fcpu.pc++))) == 0;
            return 3;
    }
    return 2;
}

#undef _fcpu

#endif

#endif