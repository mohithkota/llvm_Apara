#!/usr/bin/env python3
"""arch_fold.py FILE... -- OS / environment / vendor variant of arch_fold.py (the apara triple has none: unknown OS, environment and vendor) (2026-12-07).
llvm::Triple now knows only UnknownArch and apara, so for every compile these are compile-time constants:
  <expr>.isX86() / isARM() / ... (removed per-CPU predicates)  -> false
  <expr> == Triple::<other CPU>                              -> false
  <expr> != Triple::<other CPU>                              -> true
  switch arms 'case Triple::<other CPU>:'                    -> removed (drop_cases.py logic, one-liners too)
The result is exactly what an APARA triple computed before. Dead code left behind is removed in pass 2."""
import re, sys, subprocess, os
A = 'Darwin|DragonFly|FreeBSD|Fuchsia|IOS|KFreeBSD|Linux|Lv2|MacOSX|NetBSD|OpenBSD|Solaris|UEFI|Win32|ZOS|Haiku|RTEMS|NaCl|AIX|CUDA|NVCL|AMDHSA|PS4|PS5|ELFIAMCU|TvOS|WatchOS|DriverKit|XROS|Mesa3D|AMDPAL|HermitCore|Hurd|WASI|Emscripten|ShaderModel|LiteOS|Serenity|Vulkan|GNU|GNUABIN32|GNUABI64|GNUEABI|GNUEABIHF|GNUF32|GNUF64|GNUSF|GNUX32|GNUILP32|CODE16|EABI|EABIHF|Android|Musl|MuslEABI|MuslEABIHF|MuslX32|MSVC|Itanium|Cygnus|CoreCLR|Simulator|MacABI|Pixel|Vertex|Geometry|Hull|Domain|Compute|Library|RayGeneration|Intersection|AnyHit|ClosestHit|Miss|Callable|Mesh|Amplification|OpenHOS|Apple|PC|SCEI|Freescale|IBM|ImaginationTechnologies|MipsTechnologies|NVIDIA|CSR|AMD|Mesa|SUSE|OpenEmbedded'
PRED = 'isMacOSXVersionLT|hasDLLImportExport|hasDefaultEmulatedTLS|isAndroid|isAndroidVersionLT|isDriverKit|isGNUEnvironment|isKnownWindowsMSVCEnvironment|isMacCatalystEnvironment|isMacOSX|isMusl|isOHOSFamily|isOSAIX|isOSCygMing|isOSDarwin|isOSDragonFly|isOSEmscripten|isOSFreeBSD|isOSFuchsia|isOSGlibc|isOSHaiku|isOSHurd|isOSIAMCU|isOSKFreeBSD|isOSLinux|isOSLiteOS|isOSMSVCRT|isOSNaCl|isOSNetBSD|isOSOpenBSD|isOSSerenity|isOSSolaris|isOSWASI|isOSWindows|isOSzOS|isOpenHOS|isShaderModelOS|isShaderStageEnvironment|isSimulatorEnvironment|isTargetMachineMac|isTvOS|isUEFI|isVulkanOS|isWatchOS|isWindowsCoreCLREnvironment|isWindowsCygwinEnvironment|isWindowsGNUEnvironment|isWindowsItaniumEnvironment|isWindowsMSVCEnvironment|isXROS|isiOS'
PRED_TRUE = 'isOSUnknown'
TP = r'(?:(?:llvm::)?Triple::(?:OSType::|EnvironmentType::|VendorType::)?|(?:OSType|EnvironmentType|VendorType)::)'
CHAIN = r'(?:[A-Za-z_]\w*(?:<[^<>()]*>)?(?:\((?:[^()]|\([^()]*\))*\))?(?:\.|->|::))+'
pred = re.compile(r'(?:!\s*)?' + CHAIN + r'(?:' + PRED + r')\((?:[^()]|\([^()]*\))*\)')
predt = re.compile(r'(?:!\s*)?' + CHAIN + r'(?:' + PRED_TRUE + r')\(\)')
LHS = r'(?:(?:' + CHAIN + r')?[A-Za-z_]\w*(?:\((?:[^()]|\([^()]*\))*\))?)'  # bare calls such as getOS() too
cmp_ = re.compile(LHS + r'\s*(==|!=)\s*' + TP + r'(?:' + A + r')\b')
cmp2 = re.compile(TP + r'(?:' + A + r')\s*(==|!=)\s*' + LHS)
one = re.compile(r'^\s*case ' + TP + r'(?:' + A + r')\s*:\s*(return [^;]*;|break;)\s*(//.*)?$')   # label + statement on ONE line only
here = os.path.dirname(os.path.abspath(__file__))
for f in sys.argv[1:]:
    s = open(f).read(); o = s
    def p(m):
        g = m.group(0); lead = g[:len(g) - len(g.lstrip())]
        return lead + ('true' if g.lstrip().startswith('!') else 'false')
    s = pred.sub(p, s)
    def pt(m):
        g = m.group(0); lead = g[:len(g) - len(g.lstrip())]
        return lead + ('false' if g.lstrip().startswith('!') else 'true')
    s = predt.sub(pt, s)
    s = cmp_.sub(lambda m: 'false' if m.group(1) == '==' else 'true', s)
    s = cmp2.sub(lambda m: 'false' if m.group(1) == '==' else 'true', s)
    s = '\n'.join(l for l in s.split('\n') if not one.match(l))
    if s != o:
        open(f, 'w').write(s)
    subprocess.run([sys.executable, os.path.join(here, 'drop_cases.py'), f, r'case ' + TP + r'(' + A + r')\b'],
                   stdout=subprocess.DEVNULL)
    print(f, 'changed' if open(f).read() != o else 'unchanged')
