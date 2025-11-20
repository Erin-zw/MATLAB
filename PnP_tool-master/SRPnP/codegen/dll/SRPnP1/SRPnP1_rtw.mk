###########################################################################
## Makefile generated for component 'SRPnP1'. 
## 
## Makefile     : SRPnP1_rtw.mk
## Generated on : Wed Aug 13 15:26:43 2025
## Final product: .\SRPnP1.dll
## Product type : dynamic-library
## 
###########################################################################

###########################################################################
## MACROS
###########################################################################

# Macro Descriptions:
# PRODUCT_NAME            Name of the system to build
# MAKEFILE                Name of this makefile
# COMPILER_COMMAND_FILE   Compiler command listing model reference header paths
# CMD_FILE                Command file
# DEF_FILE                Definition file

PRODUCT_NAME              = SRPnP1
MAKEFILE                  = SRPnP1_rtw.mk
MATLAB_ROOT               = C:\PROGRA~1\MATLAB\R2024a
MATLAB_BIN                = C:\PROGRA~1\MATLAB\R2024a\bin
MATLAB_ARCH_BIN           = $(MATLAB_BIN)\win64
START_DIR                 = C:\Users\duoleimu\Documents\MATLAB\PnP_tool-master\SRPnP
TGT_FCN_LIB               = ISO_C++11
SOLVER_OBJ                = 
CLASSIC_INTERFACE         = 0
MODEL_HAS_DYNAMICALLY_LOADED_SFCNS = 
RELATIVE_PATH_TO_ANCHOR   = ..\..\..
COMPILER_COMMAND_FILE     = SRPnP1_rtw_comp.rsp
CMD_FILE                  = SRPnP1_rtw.rsp
DEF_FILE                  = $(PRODUCT_NAME).def
C_STANDARD_OPTS           = 
CPP_STANDARD_OPTS         = 
NODEBUG                   = 1

###########################################################################
## TOOLCHAIN SPECIFICATIONS
###########################################################################

# Toolchain Name:          Microsoft Visual C++ 2022 v17.0 | nmake (64-bit Windows)
# Supported Version(s):    17.0
# ToolchainInfo Version:   2024a
# Specification Revision:  1.0
# 
#-------------------------------------------
# Macros assumed to be defined elsewhere
#-------------------------------------------

# NODEBUG
# cvarsdll
# cvarsmt
# conlibsmt
# ldebug
# conflags
# cflags

#-----------
# MACROS
#-----------

MW_EXTERNLIB_DIR    = $(MATLAB_ROOT)\extern\lib\win64\microsoft
MW_LIB_DIR          = $(MATLAB_ROOT)\lib\win64
CPU                 = AMD64
APPVER              = 5.02
CVARSFLAG           = $(cvarsmt)
CFLAGS_ADDITIONAL   = -D_CRT_SECURE_NO_WARNINGS
CPPFLAGS_ADDITIONAL = -EHs -D_CRT_SECURE_NO_WARNINGS /wd4251 /Zc:__cplusplus
LIBS_TOOLCHAIN      = $(conlibs)

TOOLCHAIN_SRCS = 
TOOLCHAIN_INCS = 
TOOLCHAIN_LIBS = 

#------------------------
# BUILD TOOL COMMANDS
#------------------------

# C Compiler: Microsoft Visual C Compiler
CC = cl

# Linker: Microsoft Visual C Linker
LD = link

# C++ Compiler: Microsoft Visual C++ Compiler
CPP = cl

# C++ Linker: Microsoft Visual C++ Linker
CPP_LD = link

# Archiver: Microsoft Visual C/C++ Archiver
AR = lib

# MEX Tool: MEX Tool
MEX_PATH = $(MATLAB_ARCH_BIN)
MEX = "$(MEX_PATH)\mex"

# Download: Download
DOWNLOAD =

# Execute: Execute
EXECUTE = $(PRODUCT)

# Builder: NMAKE Utility
MAKE = nmake


#-------------------------
# Directives/Utilities
#-------------------------

CDEBUG              = -Zi
C_OUTPUT_FLAG       = -Fo
LDDEBUG             = /DEBUG
OUTPUT_FLAG         = -out:
CPPDEBUG            = -Zi
CPP_OUTPUT_FLAG     = -Fo
CPPLDDEBUG          = /DEBUG
OUTPUT_FLAG         = -out:
ARDEBUG             =
STATICLIB_OUTPUT_FLAG = -out:
MEX_DEBUG           = -g
RM                  = @del
ECHO                = @echo
MV                  = @ren
RUN                 = @cmd /C

#--------------------------------------
# "Faster Runs" Build Configuration
#--------------------------------------

ARFLAGS              = /nologo
CFLAGS               = $(cflags) $(CVARSFLAG) $(CFLAGS_ADDITIONAL) \
                       /O2 /Oy-
CPPFLAGS             = /TP $(cflags) $(CVARSFLAG) $(CPPFLAGS_ADDITIONAL) \
                       /O2 /Oy-
CPP_LDFLAGS          = $(ldebug) $(conflags) $(LIBS_TOOLCHAIN)
CPP_SHAREDLIB_LDFLAGS  = $(ldebug) $(conflags) $(LIBS_TOOLCHAIN) \
                         -dll -def:$(DEF_FILE)
DOWNLOAD_FLAGS       =
EXECUTE_FLAGS        =
LDFLAGS              = $(ldebug) $(conflags) $(LIBS_TOOLCHAIN)
MEX_CPPFLAGS         =
MEX_CPPLDFLAGS       =
MEX_CFLAGS           =
MEX_LDFLAGS          =
MAKE_FLAGS           = -f $(MAKEFILE)
SHAREDLIB_LDFLAGS    = $(ldebug) $(conflags) $(LIBS_TOOLCHAIN) \
                       -dll -def:$(DEF_FILE)



###########################################################################
## OUTPUT INFO
###########################################################################

PRODUCT = .\SRPnP1.dll
PRODUCT_TYPE = "dynamic-library"
BUILD_TYPE = "Dynamic Library"

###########################################################################
## INCLUDE PATHS
###########################################################################

INCLUDES_BUILDINFO = 

INCLUDES = $(INCLUDES_BUILDINFO)

###########################################################################
## DEFINES
###########################################################################

DEFINES_ = -DBUILDING_SRPNP1
DEFINES_CUSTOM = 
DEFINES_STANDARD = -DMODEL=SRPnP1

DEFINES = $(DEFINES_) $(DEFINES_CUSTOM) $(DEFINES_STANDARD)

###########################################################################
## SOURCE FILES
###########################################################################

SRCS = $(START_DIR)\codegen\dll\SRPnP1\rt_nonfinite.cpp $(START_DIR)\codegen\dll\SRPnP1\rtGetNaN.cpp $(START_DIR)\codegen\dll\SRPnP1\rtGetInf.cpp $(START_DIR)\codegen\dll\SRPnP1\SRPnP1_initialize.cpp $(START_DIR)\codegen\dll\SRPnP1\SRPnP1_terminate.cpp $(START_DIR)\codegen\dll\SRPnP1\SRPnP1.cpp $(START_DIR)\codegen\dll\SRPnP1\mldivide.cpp $(START_DIR)\codegen\dll\SRPnP1\norm.cpp $(START_DIR)\codegen\dll\SRPnP1\roots.cpp $(START_DIR)\codegen\dll\SRPnP1\xgeev.cpp $(START_DIR)\codegen\dll\SRPnP1\xnrm2.cpp $(START_DIR)\codegen\dll\SRPnP1\minOrMax.cpp $(START_DIR)\codegen\dll\SRPnP1\calcampose.cpp $(START_DIR)\codegen\dll\SRPnP1\svd.cpp $(START_DIR)\codegen\dll\SRPnP1\xzlangeM.cpp $(START_DIR)\codegen\dll\SRPnP1\xdotc.cpp $(START_DIR)\codegen\dll\SRPnP1\xzgebal.cpp $(START_DIR)\codegen\dll\SRPnP1\xdlahqr.cpp $(START_DIR)\codegen\dll\SRPnP1\xdlanv2.cpp $(START_DIR)\codegen\dll\SRPnP1\nullAssignment.cpp $(START_DIR)\codegen\dll\SRPnP1\xaxpy.cpp $(START_DIR)\codegen\dll\SRPnP1\xrotg.cpp $(START_DIR)\codegen\dll\SRPnP1\xrot.cpp $(START_DIR)\codegen\dll\SRPnP1\xswap.cpp $(START_DIR)\codegen\dll\SRPnP1\RefineGaussNewton.cpp $(START_DIR)\codegen\dll\SRPnP1\xzlascl.cpp $(START_DIR)\codegen\dll\SRPnP1\polyval.cpp $(START_DIR)\codegen\dll\SRPnP1\SRPnP1_rtwutil.cpp

ALL_SRCS = $(SRCS)

###########################################################################
## OBJECTS
###########################################################################

OBJS = rt_nonfinite.obj rtGetNaN.obj rtGetInf.obj SRPnP1_initialize.obj SRPnP1_terminate.obj SRPnP1.obj mldivide.obj norm.obj roots.obj xgeev.obj xnrm2.obj minOrMax.obj calcampose.obj svd.obj xzlangeM.obj xdotc.obj xzgebal.obj xdlahqr.obj xdlanv2.obj nullAssignment.obj xaxpy.obj xrotg.obj xrot.obj xswap.obj RefineGaussNewton.obj xzlascl.obj polyval.obj SRPnP1_rtwutil.obj

ALL_OBJS = $(OBJS)

###########################################################################
## PREBUILT OBJECT FILES
###########################################################################

PREBUILT_OBJS = 

###########################################################################
## LIBRARIES
###########################################################################

LIBS = 

###########################################################################
## SYSTEM LIBRARIES
###########################################################################

SYSTEM_LIBS = 

###########################################################################
## ADDITIONAL TOOLCHAIN FLAGS
###########################################################################

#---------------
# C Compiler
#---------------

CFLAGS_ = /source-charset:utf-8
CFLAGS_BASIC = $(DEFINES) @$(COMPILER_COMMAND_FILE)

CFLAGS = $(CFLAGS) $(CFLAGS_) $(CFLAGS_BASIC)

#-----------------
# C++ Compiler
#-----------------

CPPFLAGS_ = /source-charset:utf-8
CPPFLAGS_BASIC = $(DEFINES) @$(COMPILER_COMMAND_FILE)

CPPFLAGS = $(CPPFLAGS) $(CPPFLAGS_) $(CPPFLAGS_BASIC)

###########################################################################
## INLINED COMMANDS
###########################################################################


!include $(MATLAB_ROOT)\rtw\c\tools\vcdefs.mak


###########################################################################
## PHONY TARGETS
###########################################################################

.PHONY : all build clean info prebuild download execute set_environment_variables


all : build
	@cmd /C "@echo ### Successfully generated all binary outputs."


build : set_environment_variables prebuild $(PRODUCT)


prebuild : 


download : $(PRODUCT)


execute : download


set_environment_variables : 
	@set INCLUDE=$(INCLUDES);$(INCLUDE)
	@set LIB=$(LIB)


###########################################################################
## FINAL TARGET
###########################################################################

#----------------------------------------
# Create a dynamic library
#----------------------------------------

$(PRODUCT) : $(OBJS) $(PREBUILT_OBJS)
	@cmd /C "@echo ### Creating dynamic library "$(PRODUCT)" ..."
	$(CPP_LD) $(CPP_SHAREDLIB_LDFLAGS) -out:$(PRODUCT) @$(CMD_FILE) $(SYSTEM_LIBS) $(TOOLCHAIN_LIBS)
	@cmd /C "@echo ### Created: $(PRODUCT)"


###########################################################################
## INTERMEDIATE TARGETS
###########################################################################

#---------------------
# SOURCE-TO-OBJECT
#---------------------

.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


.cc.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


.cxx.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(RELATIVE_PATH_TO_ANCHOR)}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(RELATIVE_PATH_TO_ANCHOR)}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(RELATIVE_PATH_TO_ANCHOR)}.cc.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(RELATIVE_PATH_TO_ANCHOR)}.cxx.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(START_DIR)\codegen\dll\SRPnP1}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(START_DIR)\codegen\dll\SRPnP1}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(START_DIR)\codegen\dll\SRPnP1}.cc.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(START_DIR)\codegen\dll\SRPnP1}.cxx.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(START_DIR)}.c.obj :
	$(CC) $(CFLAGS) -Fo"$@" "$<"


{$(START_DIR)}.cpp.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(START_DIR)}.cc.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


{$(START_DIR)}.cxx.obj :
	$(CPP) $(CPPFLAGS) -Fo"$@" "$<"


rt_nonfinite.obj : "$(START_DIR)\codegen\dll\SRPnP1\rt_nonfinite.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\rt_nonfinite.cpp"


rtGetNaN.obj : "$(START_DIR)\codegen\dll\SRPnP1\rtGetNaN.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\rtGetNaN.cpp"


rtGetInf.obj : "$(START_DIR)\codegen\dll\SRPnP1\rtGetInf.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\rtGetInf.cpp"


SRPnP1_initialize.obj : "$(START_DIR)\codegen\dll\SRPnP1\SRPnP1_initialize.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\SRPnP1_initialize.cpp"


SRPnP1_terminate.obj : "$(START_DIR)\codegen\dll\SRPnP1\SRPnP1_terminate.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\SRPnP1_terminate.cpp"


SRPnP1.obj : "$(START_DIR)\codegen\dll\SRPnP1\SRPnP1.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\SRPnP1.cpp"


mldivide.obj : "$(START_DIR)\codegen\dll\SRPnP1\mldivide.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\mldivide.cpp"


norm.obj : "$(START_DIR)\codegen\dll\SRPnP1\norm.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\norm.cpp"


roots.obj : "$(START_DIR)\codegen\dll\SRPnP1\roots.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\roots.cpp"


xgeev.obj : "$(START_DIR)\codegen\dll\SRPnP1\xgeev.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\xgeev.cpp"


xnrm2.obj : "$(START_DIR)\codegen\dll\SRPnP1\xnrm2.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\xnrm2.cpp"


minOrMax.obj : "$(START_DIR)\codegen\dll\SRPnP1\minOrMax.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\minOrMax.cpp"


calcampose.obj : "$(START_DIR)\codegen\dll\SRPnP1\calcampose.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\calcampose.cpp"


svd.obj : "$(START_DIR)\codegen\dll\SRPnP1\svd.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\svd.cpp"


xzlangeM.obj : "$(START_DIR)\codegen\dll\SRPnP1\xzlangeM.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\xzlangeM.cpp"


xdotc.obj : "$(START_DIR)\codegen\dll\SRPnP1\xdotc.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\xdotc.cpp"


xzgebal.obj : "$(START_DIR)\codegen\dll\SRPnP1\xzgebal.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\xzgebal.cpp"


xdlahqr.obj : "$(START_DIR)\codegen\dll\SRPnP1\xdlahqr.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\xdlahqr.cpp"


xdlanv2.obj : "$(START_DIR)\codegen\dll\SRPnP1\xdlanv2.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\xdlanv2.cpp"


nullAssignment.obj : "$(START_DIR)\codegen\dll\SRPnP1\nullAssignment.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\nullAssignment.cpp"


xaxpy.obj : "$(START_DIR)\codegen\dll\SRPnP1\xaxpy.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\xaxpy.cpp"


xrotg.obj : "$(START_DIR)\codegen\dll\SRPnP1\xrotg.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\xrotg.cpp"


xrot.obj : "$(START_DIR)\codegen\dll\SRPnP1\xrot.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\xrot.cpp"


xswap.obj : "$(START_DIR)\codegen\dll\SRPnP1\xswap.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\xswap.cpp"


RefineGaussNewton.obj : "$(START_DIR)\codegen\dll\SRPnP1\RefineGaussNewton.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\RefineGaussNewton.cpp"


xzlascl.obj : "$(START_DIR)\codegen\dll\SRPnP1\xzlascl.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\xzlascl.cpp"


polyval.obj : "$(START_DIR)\codegen\dll\SRPnP1\polyval.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\polyval.cpp"


SRPnP1_rtwutil.obj : "$(START_DIR)\codegen\dll\SRPnP1\SRPnP1_rtwutil.cpp"
	$(CPP) $(CPPFLAGS) -Fo"$@" "$(START_DIR)\codegen\dll\SRPnP1\SRPnP1_rtwutil.cpp"


###########################################################################
## DEPENDENCIES
###########################################################################

$(ALL_OBJS) : rtw_proj.tmw $(COMPILER_COMMAND_FILE) $(MAKEFILE)


###########################################################################
## MISCELLANEOUS TARGETS
###########################################################################

info : 
	@cmd /C "@echo ### PRODUCT = $(PRODUCT)"
	@cmd /C "@echo ### PRODUCT_TYPE = $(PRODUCT_TYPE)"
	@cmd /C "@echo ### BUILD_TYPE = $(BUILD_TYPE)"
	@cmd /C "@echo ### INCLUDES = $(INCLUDES)"
	@cmd /C "@echo ### DEFINES = $(DEFINES)"
	@cmd /C "@echo ### ALL_SRCS = $(ALL_SRCS)"
	@cmd /C "@echo ### ALL_OBJS = $(ALL_OBJS)"
	@cmd /C "@echo ### LIBS = $(LIBS)"
	@cmd /C "@echo ### MODELREF_LIBS = $(MODELREF_LIBS)"
	@cmd /C "@echo ### SYSTEM_LIBS = $(SYSTEM_LIBS)"
	@cmd /C "@echo ### TOOLCHAIN_LIBS = $(TOOLCHAIN_LIBS)"
	@cmd /C "@echo ### CFLAGS = $(CFLAGS)"
	@cmd /C "@echo ### LDFLAGS = $(LDFLAGS)"
	@cmd /C "@echo ### SHAREDLIB_LDFLAGS = $(SHAREDLIB_LDFLAGS)"
	@cmd /C "@echo ### CPPFLAGS = $(CPPFLAGS)"
	@cmd /C "@echo ### CPP_LDFLAGS = $(CPP_LDFLAGS)"
	@cmd /C "@echo ### CPP_SHAREDLIB_LDFLAGS = $(CPP_SHAREDLIB_LDFLAGS)"
	@cmd /C "@echo ### ARFLAGS = $(ARFLAGS)"
	@cmd /C "@echo ### MEX_CFLAGS = $(MEX_CFLAGS)"
	@cmd /C "@echo ### MEX_CPPFLAGS = $(MEX_CPPFLAGS)"
	@cmd /C "@echo ### MEX_LDFLAGS = $(MEX_LDFLAGS)"
	@cmd /C "@echo ### MEX_CPPLDFLAGS = $(MEX_CPPLDFLAGS)"
	@cmd /C "@echo ### DOWNLOAD_FLAGS = $(DOWNLOAD_FLAGS)"
	@cmd /C "@echo ### EXECUTE_FLAGS = $(EXECUTE_FLAGS)"
	@cmd /C "@echo ### MAKE_FLAGS = $(MAKE_FLAGS)"


clean : 
	$(ECHO) "### Deleting all derived files ..."
	@if exist $(PRODUCT) $(RM) $(PRODUCT)
	$(RM) $(ALL_OBJS)
	$(ECHO) "### Deleted all derived files."


