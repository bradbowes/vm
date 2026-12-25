; FACTORIAL

   jmp main
fac:
   ilocal 1 1 3
   ildi i2 1
   igt i3 i1 i2
   bnz i1 continue
   ildi i0 1
   ret
continue:
   isub i4 i1 i2
   ipush 1 i4
   call fac
   ipop i5 0
   imul i0 i1 i5
   ret

main:
   ilocal 1 0 1
   ildi i1 5
   ipush 1 i1
   call fac
   ipop i0 0
   halt
