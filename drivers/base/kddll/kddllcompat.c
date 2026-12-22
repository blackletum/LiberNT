/*
 * PROJECT:     ReactOS Kernel Debugger Transport DLL
 * LICENSE:     GPL-2.0-or-later (https://spdx.org/licenses/GPL-2.0-or-later)
 *              or MIT (https://spdx.org/licenses/MIT)
 * PURPOSE:     NT 6.2+ forward-compatible entry-points
 * COPYRIGHT:   Copyright 2026 Hermès Bélusca-Maïto <hermes.belusca-maito@reactos.org>
 *
 * REFERENCES:  https://reactos.org/wiki/Techwiki:Kd
 */

#ifndef UNIMPLEMENTED
#define UNIMPLEMENTED
#endif

/* FUNCTIONS ******************************************************************/

#if (NTDDI_VERSION >= NTDDI_WIN8) || defined(__REACTOS__)

VOID
NTAPI
PoSetHiberRange(
    _In_opt_ PVOID HiberContext,
    _In_ ULONG Flags,
    _In_ PVOID StartPage,
    _In_ ULONG_PTR Length,
    _In_ ULONG PageTag);

VOID
NTAPI
KdSetHiberRange(
#if (NTDDI_VERSION >= NTDDI_WIN10) || defined(__REACTOS__)
    _Inout_opt_ PKD_CONTEXT Context
#endif
)
{
    /* Mark the KD DLL code memory area so that it can be properly
     * handled during hibernate and resume from hibernate */
    PoSetHiberRange(NULL, 0x10000, KdSetHiberRange, 0, 'lDdK');
}

#endif // (NTDDI_VERSION >= NTDDI_WIN8) || __REACTOS__

#if (NTDDI_VERSION >= NTDDI_WIN10) || defined(__REACTOS__)

NTSTATUS
NTAPI
KdD0Transition(VOID);

NTSTATUS
NTAPI
KdD3Transition(VOID);

NTSTATUS
NTAPI
KdPower(
    _In_ ULONG State,
    _Inout_opt_ PKD_CONTEXT Context)
{
    UNREFERENCED_PARAMETER(Context);

    switch (State & 0x0F)
    {
    case PowerDeviceD0:
        return KdD0Transition();
    case PowerDeviceD3:
        return KdD3Transition();
    default:
        /* Windows doesn't invoke this routine with any other power transitions */
        return STATUS_INVALID_PARAMETER;
    }
}


NTSTATUS
NTAPI
KdDebuggerInitialize0(
    _In_opt_ PLOADER_PARAMETER_BLOCK LoaderBlock);

NTSTATUS
NTAPI
KdDebuggerInitialize1(
    _In_opt_ PLOADER_PARAMETER_BLOCK LoaderBlock);

NTSTATUS
NTAPI
KdInitialize(
    _In_ ULONG Phase,
    _Inout_opt_ PVOID Buffer,
    _Inout_opt_ PKD_CONTEXT Context)
{
    UNREFERENCED_PARAMETER(Context);

    switch (Phase)
    {
    case 0:
        return KdDebuggerInitialize0((PLOADER_PARAMETER_BLOCK)Buffer);
    case 1:
        return KdDebuggerInitialize1((PLOADER_PARAMETER_BLOCK)Buffer);
    case 2: case 3: case 4:
        /* Not currently implemented in ReactOS */
        UNIMPLEMENTED;
        return STATUS_NOT_IMPLEMENTED;
    default:
        /* Windows doesn't invoke this routine at any other phases */
        return STATUS_INVALID_PARAMETER;
    }
}

#endif // (NTDDI_VERSION >= NTDDI_WIN10) || __REACTOS__

/* EOF */
