Stack_Size      EQU     0x00000400
				AREA    STACK, NOINIT, READWRITE, ALIGN=3
Stack_Mem       SPACE   Stack_Size;Stack_Mem label名 stack_size 申请长度 SPACE就是申请某一长度的内存并且不初始化
__initial_sp

Heap_Size       EQU     0x00000800
				AREA    STACK, NOINIT, READWRITE, ALIGN=3
__heap_base
Heap_Mem        SPACE   Heap_Size
__heap_limit
;***********************************************************************;
				AREA    RESET, DATA, READONLY
                EXPORT  __Vectors
                EXPORT  __Vectors_End
                EXPORT  __Vectors_Size

__Vectors       DCD     __initial_sp                        
                DCD     Reset_Handler
__Vectors_End

__Vectors_Size  DCD 		__Vectors_End - __Vectors


				AREA    |.text|, CODE, READONLY
Reset_Handler   PROC
				EXPORT  Reset_Handler  [WEAK]
				IMPORT  __main	
				IMPORT  SystemInit
                LDR     R0, =SystemInit
                BLX     R0;l都知道是改变lr的值 x表示会按照函数去对汇编指令集适配 thrumb为1
                LDR     R0, =__main
                BX      R0
                ENDP
				
                
				EXPORT  __initial_sp;这个一定要写

					
				END