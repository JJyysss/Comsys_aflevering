start:
        add  r1,r0,100
        add  r2,r0,0
        add  r3,r0,0

loop:
        jcc  gteu,r3,r1,end
        add  r3,r3,1
        add  r2,r2,r3
        jmp  r0,r0,loop

end:
        add  r7,r0,11
        sys
        add  r7,r0,12
        sys
        add  r7,r0,10
        sys