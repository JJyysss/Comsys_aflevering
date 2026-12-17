start:
        add  r1,r0,100
        add  r2,r0,0
        add  r3,r0,0
        add  r4,r0,1024

init_loop:
        jcc  gteu,r3,r1,init_end
        add  r5,r3,1
        st   r5,(r4+r3)
        add  r3,r3,1
        jmp  r0,r0,init_loop

init_end:
        add  r3,r0,0

sum_loop:
        jcc  gteu,r3,r1,end
        ld   r5,(r4+r3)
        add  r2,r2,r5
        add  r3,r3,1
        jmp  r0,r0,sum_loop

end:
        add  r7,r0,11
        sys
        add  r7,r0,12
        sys
        add  r7,r0,10
        sys