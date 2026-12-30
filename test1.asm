; FACTORIAL

.text

   jmp main
fac:
   ilocal 1 1 3         ; fac (n); locals k, cmp, next, acc
   ildi i2 1            ; k = 1
   igt i3 i1 i2         ; cmp = n > k
   bnz i3 continue      ; if cmp then goto continue
   ildi i0 1            ; else return n
   ret
continue:
   isub i4 i1 i2        ; next = n - 1
   ipush 1 i4           ;
   call fac             ;
   ipop i5 0            ; acc = fac (next)
   imul i0 i1 i5        ; return acc
   ret

main:
   ilocal 1 0 1         ; main (); locals k
   ildi i1 5            ; k = 5
   ipush 1 i1
   call fac
   ipop i0 0            ; return fac (k)
   halt

;----------------------

.data

msg:
   .string   "Hello, world!\nHow are you?\n"
   .string        "Mary had a little lamb."

n: .int        42
f: .real       1.634624573