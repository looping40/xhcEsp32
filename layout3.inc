[XHC_HB04_BUTTONS]
# use button names according to layout file LIB:xhc-hb04-layout{n}.cfg
# note: "start-pause" is connected for standard behavior
#        controlling halui.pause/halui.resume/halui.run
# these are examples, edit as required:

goto-zero   = halui.mdi-command-00
# synthesized per-axis buttons for goto-zero button:
goto-zero-x = halui.mdi-command-01
goto-zero-y = halui.mdi-command-02
goto-zero-z = halui.mdi-command-03
goto-zero-a = halui.mdi-command-04

start-pause = std_start_pause
rewind      = halui.program.step
# probe-input for simulating a probe:
probe-z     = motion.probe-input
macro-3     = ""

half        = ""
# synthesized per-axis buttons for half button:
half-x      = ""
half-y      = ""
half-z      = ""
half-a      = ""

zero        = halui.mdi-command-05
# synthesized per-axis buttons for zero button:
zero-x      = halui.mdi-command-06
zero-y      = halui.mdi-command-07
zero-z      = halui.mdi-command-08
zero-a      = halui.mdi-command-09

safe-z      = halui.mdi-command-10
# in this sim, home-all only works first time, hold down till finished:
home        = halui.home-all
macro-1     = ""
macro-2     = ""
spindle     = halui.spindle.0.start
step-up     = xhc-hb04.stepsize-up
step-down   = xhc-hb04.stepsize-down
mode        = ""
macro-6     = ""
macro-7     = ""
stop        = halui.program.stop
reset       = halui.estop.activate
home-x      = halui.joint.0.home
home-y      = halui.joint.1.home
home-z      = halui.joint.2.home
home-a      = halui.joint.3.home

[HALUI]
# these are examples, edit as required:
# a halui hal pin is created for each MDI_COMMAND below
# halui.mdi-command-00, halui.mdi-command-01,... etc
#0
MDI_COMMAND=G0 X0 Y0 Z0
#1
MDI_COMMAND=G0 X0
#2
MDI_COMMAND=G0 Y0
#3
MDI_COMMAND=G0 Z0
#4
MDI_COMMAND=G0 A0
#5
MDI_COMMAND=G10 L20 P0 X0 Y0 Z0
#6
MDI_COMMAND=G10 L20 P0 X0
#7
MDI_COMMAND=G10 L20 P0 Y0
#8
MDI_COMMAND=G10 L20 P0 Z0
#9
MDI_COMMAND=G10 L20 P0 A0
#10
MDI_COMMAND=(debug, example: mdi-10)
#11
MDI_COMMAND=(debug, example: mdi-11)
#12
MDI_COMMAND= (debug, example: mdi-12)
#13
MDI_COMMAND= (debug, example: mdi-13)
#14
MDI_COMMAND= M101
#15
MDI_COMMAND= (debug, example: mdi-15)
