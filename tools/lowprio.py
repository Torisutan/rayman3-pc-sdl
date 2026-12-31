"""Importing this gives the script the lowest CPU priority; the processes it starts inherit it."""
import ctypes
import os
import sys

if sys.platform == "win32":
    _k = ctypes.windll.kernel32
    _k.GetCurrentProcess.restype = ctypes.c_void_p
    if not _k.SetPriorityClass(ctypes.c_void_p(_k.GetCurrentProcess()), 0x40):  # IDLE_PRIORITY_CLASS
        raise ctypes.WinError()
else:
    os.nice(19)
