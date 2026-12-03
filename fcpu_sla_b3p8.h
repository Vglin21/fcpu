#ifndef FCPU_SLA_B3P8_H
#define FCPU_SLA_B3P8_H

#include <stdint.h>

#ifndef FCPU_UINT
typedef uint8_t  fcpu_byte;
typedef uint16_t fcpu_word;
typedef uint32_t fcpu_dword;
typedef uint64_t fcpu_qword;
#endif

#ifdef FCPU_NAME
    #undef FCPU_NAME
#endif
#define FCPU_NAME "SLA-B3P8"

#ifdef FCPU_CLOCK_SPEED
    #undef FCPU_CLOCK_SPEED
#endif
#define FCPU_CLOCK_SPEED 3800

#ifndef fcpu_write
    #define fcpu_write(a,v) vmm_write(a,v)
#endif
#ifndef fcpu_read
    #define fcpu_read(a) vmm_read(a)
#endif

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
void sla_b3p8_reset(void);
fcpu_byte sla_b3p8_step(void);
#ifdef __cplusplus
}
#endif

#ifndef FCPU_NO_ALIASES
    #ifdef fcpu_reset
        #undef fcpu_reset
    #endif
    #define fcpu_reset() sla_b3p8_reset()
    #ifdef fcpu_step
        #undef fcpu_step
    #endif
    #define fcpu_step()  sla_b3p8_step()
#endif

#define FCPU_IMPLEMENTATION
#define FCPU_NO_VMM

#endif
#if (defined(SLA_B3P8_IMPLEMENTATION) || defined(FCPU_IMPLEMENTATION) || defined(VGLIN_IMPLEMENTATION)) && !defined(SLA_B3P8_IMPLEMENTATION_INCLUDED)
#define SLA_B3P8_IMPLEMENTATION_INCLUDED (1)

#if !defined(VMM_H) && !defined(FCPU_NO_VMM) 
    #error "fcpu: no memory map given"
#endif

typedef struct {
    fcpu_byte pc;
    fcpu_byte flags;
    struct {
        fcpu_byte a;
    } reg;
} sla_b3p8_state;

#ifdef _fcpu
    #undef _fcpu
#endif

#define _fcpu _sla_b3p8
sla_b3p8_state _fcpu = {0};

void sla_b3p8_reset(void) {
    _fcpu.pc = 0;
    _fcpu.flags = 0;
    _fcpu.reg.a = 0;
}

fcpu_byte sla_b3p8_step(void) {
    switch (fcpu_read(_fcpu.pc++)) {
        case OP_INC:
            _fcpu.flags = (++_fcpu.reg.a) == 0;
            return 2;
        case OP_DEC:
            _fcpu.flags = (--_fcpu.reg.a) == 0;
            return 2;
        case OP_LDA_I:
            _fcpu.flags = (_fcpu.reg.a = fcpu_read(_fcpu.pc++)) == 0;
            return 2;
        case OP_LDA_Z:
            _fcpu.flags = (_fcpu.reg.a = fcpu_read(fcpu_read(_fcpu.pc++))) == 0;
            return 3;
        case OP_STA:
            fcpu_write(fcpu_read(_fcpu.pc++), _fcpu.reg.a);
            return 3;
        case OP_JMP:
            _fcpu.pc = fcpu_read(_fcpu.pc++);
            return 2;
        case OP_BEQ:
            if (_fcpu.flags) {
                _fcpu.pc += (int8_t)fcpu_read(_fcpu.pc++);
                return 3;
            } else {
                _fcpu.pc++;
                return 2;
            }
        case OP_BNE:
            if (!_fcpu.flags) {
                _fcpu.pc += (int8_t)fcpu_read(_fcpu.pc++);
                return 3;
            } else {
                _fcpu.pc++;
                return 2;
            }
        case OP_ADD_I:
            _fcpu.flags = (_fcpu.reg.a += fcpu_read(_fcpu.pc++)) == 0;
            return 2;
        case OP_ADD_Z:
            _fcpu.flags = (_fcpu.reg.a += fcpu_read(fcpu_read(_fcpu.pc++))) == 0;
            return 3;
        case OP_SUB_I:
            _fcpu.flags = (_fcpu.reg.a -= fcpu_read(_fcpu.pc++)) == 0;
            return 2;
        case OP_SUB_Z:
            _fcpu.flags = (_fcpu.reg.a -= fcpu_read(fcpu_read(_fcpu.pc++))) == 0;
            return 3;
        case OP_ORA_I:
            _fcpu.flags = (_fcpu.reg.a |= fcpu_read(_fcpu.pc++)) == 0;
            return 2;
        case OP_ORA_Z:
            _fcpu.flags = (_fcpu.reg.a |= fcpu_read(fcpu_read(_fcpu.pc++))) == 0;
            return 3;
        case OP_AND_I:
            _fcpu.flags = (_fcpu.reg.a &= fcpu_read(_fcpu.pc++)) == 0;
            return 2;
        case OP_AND_Z:
            _fcpu.flags = (_fcpu.reg.a &= fcpu_read(fcpu_read(_fcpu.pc++))) == 0;
            return 3;
    }
    return 2;
}

#undef _fcpu
#endif