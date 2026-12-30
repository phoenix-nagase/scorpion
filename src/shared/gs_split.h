#ifndef GS_SPLIT_H
#define GS_SPLIT_H

#include "gs_divide.h"
#include "gte_io.h"

/* FAKE(asm): these routines recurse on scratch space, preserving a0-a3.
 * Subdivision emits four packets at the last level using t0-t3 as arguments. */
#define REG(type,name,n) register type name __asm__("$" #n)
#define KEEP(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define ADD(x,a,b) __asm__ volatile("add %0,%1,%2" : "=r"(x) : "r"(a), "r"(b))
#define POINT(x,i) __asm__ volatile("addiu %0,%1," #i : "=r"(x) : "r"(frame))
#define SAVE_LINK() __asm__ volatile("move %0,$31" : "=r"(halfH))
#define RESTORE_LINK() __asm__ volatile("move $31,%0" : : "r"(halfH))
#define SAVE_PARENT(i) __asm__ volatile("sw $31," #i "(%0)" : : "r"(frame) : "memory")
#define RESTORE_PARENT(i) __asm__ volatile("lw $31," #i "(%0)" : : "r"(frame) : "memory")
#define CALL(name,args...) __asm__ volatile("jal " #name : "=r"(out) : "0"(out), "r"(work), "r"(level), "r"(frame), args : "memory")
#define RECURSE(name) CALL(name,"r"(frame))
#define EMIT3(name) CALL(name,"r"(p), "r"(q), "r"(r))
#define EMIT4(name) CALL(name,"r"(p), "r"(q), "r"(r), "r"(s))
#define LINK(i) (*(GsCorner **)(frame + (i)))
#define RETURN() { result = out; KEEP(result); return result; }

#endif
