; RUN: opt -p sjlj-eh-prepare %s -S -o - | FileCheck %s

; The PHIs of a landing pad are demoted in the order they appear in the block, so
; the stack slots (inserted at the top of the entry block, hence in reverse) do
; not depend on where the PHI nodes happen to be in memory.

declare void @may_throw()
declare void @consume(i32, i32, i32, i32)
declare i32 @__gxx_personality_sj0(...)

define i32 @test_phi_block_order(i1 %c) personality ptr @__gxx_personality_sj0 {
entry:
  br i1 %c, label %a, label %b

a:
  invoke void @may_throw() to label %ret unwind label %lpad

b:
  invoke void @may_throw() to label %ret unwind label %lpad

lpad:
  %first = phi i32 [ 1, %a ], [ 2, %b ]
  %second = phi i32 [ 3, %a ], [ 4, %b ]
  %third = phi i32 [ 5, %a ], [ 6, %b ]
  %fourth = phi i32 [ 7, %a ], [ 8, %b ]
  %lp = landingpad { ptr, i32 } cleanup
  call void @consume(i32 %first, i32 %second, i32 %third, i32 %fourth)
  resume { ptr, i32 } %lp

ret:
  ret i32 0
}

; CHECK-LABEL: @test_phi_block_order(
; CHECK:       %fourth.reg2mem = alloca i32
; CHECK:       %third.reg2mem = alloca i32
; CHECK:       %second.reg2mem = alloca i32
; CHECK:       %first.reg2mem = alloca i32
