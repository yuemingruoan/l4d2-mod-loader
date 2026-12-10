constexpr size_t kIphlpapiExportCount = 313;
static const char* const kIphlpapiExportNames[kIphlpapiExportCount] = {
    "AddIPAddress",
    "AllocateAndGetInterfaceInfoFromStack",
    "AllocateAndGetIpAddrTableFromStack",
    "CancelIPChangeNotify",
    "CancelIfTimestampConfigChange",
    "CancelMibChangeNotify2",
    "CaptureInterfaceHardwareCrossTimestamp",
    "CloseCompartment",
    "CloseGetIPPhysicalInterfaceForDestination",
    "ConvertCompartmentGuidToId",
    "ConvertCompartmentIdToGuid",
    "ConvertGuidToStringA",
    "ConvertGuidToStringW",
    "ConvertInterfaceAliasToLuid",
    "ConvertInterfaceGuidToLuid",
    "ConvertInterfaceIndexToLuid",
    "ConvertInterfaceLuidToAlias",
    "ConvertInterfaceLuidToGuid",
    "ConvertInterfaceLuidToIndex",
    "ConvertInterfaceLuidToNameA",
    "ConvertInterfaceLuidToNameW",
    "ConvertInterfaceNameToLuidA",
    "ConvertInterfaceNameToLuidW",
    "ConvertInterfacePhysicalAddressToLuid",
    "ConvertIpv4MaskToLength",
    "ConvertLengthToIpv4Mask",
    "ConvertRemoteInterfaceAliasToLuid",
    "ConvertRemoteInterfaceGuidToLuid",
    "ConvertRemoteInterfaceIndexToLuid",
    "ConvertRemoteInterfaceLuidToAlias",
    "ConvertRemoteInterfaceLuidToGuid",
    "ConvertRemoteInterfaceLuidToIndex",
    "ConvertStringToGuidA",
    "ConvertStringToGuidW",
    "ConvertStringToInterfacePhysicalAddress",
    "CreateAnycastIpAddressEntry",
    "CreateCompartment",
    "CreateFlVirtualInterface",
    "CreateIpForwardEntry",
    "CreateIpForwardEntry2",
    "CreateIpNetEntry",
    "CreateIpNetEntry2",
    "CreatePersistentTcpPortReservation",
    "CreatePersistentUdpPortReservation",
    "CreateProxyArpEntry",
    "CreateSortedAddressPairs",
    "CreateUnicastIpAddressEntry",
    "DeleteAnycastIpAddressEntry",
    "DeleteCompartment",
    "DeleteFlVirtualInterface",
    "DeleteIPAddress",
    "DeleteIpForwardEntry",
    "DeleteIpForwardEntry2",
    "DeleteIpNetEntry",
    "DeleteIpNetEntry2",
    "DeletePersistentTcpPortReservation",
    "DeletePersistentUdpPortReservation",
    "DeleteProxyArpEntry",
    "DeleteUnicastIpAddressEntry",
    "DisableMediaSense",
    "EnableRouter",
    "FlushIpNetTable",
    "FlushIpNetTable2",
    "FlushIpPathTable",
    "FreeDnsSettings",
    "FreeInterfaceDnsSettings",
    "FreeMibTable",
    "GetAdapterIndex",
    "GetAdapterOrderMap",
    "GetAdaptersAddresses",
    "GetAdaptersInfo",
    "GetAnycastIpAddressEntry",
    "GetAnycastIpAddressTable",
    "GetBestInterface",
    "GetBestInterfaceEx",
    "GetBestRoute",
    "GetBestRoute2",
    "GetCurrentThreadCompartmentId",
    "GetCurrentThreadCompartmentScope",
    "GetDefaultCompartmentId",
    "GetDnsSettings",
    "GetExtendedTcpTable",
    "GetExtendedUdpTable",
    "GetFlVirtualInterface",
    "GetFlVirtualInterfaceTable",
    "GetFriendlyIfIndex",
    "GetIcmpStatistics",
    "GetIcmpStatisticsEx",
    "GetIfEntry",
    "GetIfEntry2",
    "GetIfEntry2Ex",
    "GetIfStackTable",
    "GetIfTable",
    "GetIfTable2",
    "GetIfTable2Ex",
    "GetInterfaceActiveTimestampCapabilities",
    "GetInterfaceCompartmentId",
    "GetInterfaceCurrentTimestampCapabilities",
    "GetInterfaceDnsSettings",
    "GetInterfaceHardwareTimestampCapabilities",
    "GetInterfaceInfo",
    "GetInterfaceSupportedTimestampCapabilities",
    "GetInvertedIfStackTable",
    "GetIpAddrTable",
    "GetIpErrorString",
    "GetIpForwardEntry2",
    "GetIpForwardTable",
    "GetIpForwardTable2",
    "GetIpInterfaceEntry",
    "GetIpInterfaceTable",
    "GetIpNetEntry2",
    "GetIpNetTable",
    "GetIpNetTable2",
    "GetIpNetworkConnectionBandwidthEstimates",
    "GetIpPathEntry",
    "GetIpPathTable",
    "GetIpStatistics",
    "GetIpStatisticsEx",
    "GetJobCompartmentId",
    "GetMulticastIpAddressEntry",
    "GetMulticastIpAddressTable",
    "GetNetworkConnectivityHint",
    "GetNetworkConnectivityHintForInterface",
    "GetNetworkInformation",
    "GetNetworkParams",
    "GetNumberOfInterfaces",
    "GetOwnerModuleFromPidAndInfo",
    "GetOwnerModuleFromTcp6Entry",
    "GetOwnerModuleFromTcpEntry",
    "GetOwnerModuleFromUdp6Entry",
    "GetOwnerModuleFromUdpEntry",
    "GetPerAdapterInfo",
    "GetPerTcp6ConnectionEStats",
    "GetPerTcp6ConnectionStats",
    "GetPerTcpConnectionEStats",
    "GetPerTcpConnectionStats",
    "GetRTTAndHopCount",
    "GetSessionCompartmentId",
    "GetTcp6Table",
    "GetTcp6Table2",
    "GetTcpStatistics",
    "GetTcpStatisticsEx",
    "GetTcpStatisticsEx2",
    "GetTcpTable",
    "GetTcpTable2",
    "GetTeredoPort",
    "GetUdp6Table",
    "GetUdpStatistics",
    "GetUdpStatisticsEx",
    "GetUdpStatisticsEx2",
    "GetUdpTable",
    "GetUniDirectionalAdapterInfo",
    "GetUnicastIpAddressEntry",
    "GetUnicastIpAddressTable",
    "GetWPAOACSupportLevel",
    "Icmp6CreateFile",
    "Icmp6ParseReplies",
    "Icmp6SendEcho2",
    "IcmpCloseHandle",
    "IcmpCreateFile",
    "IcmpParseReplies",
    "IcmpSendEcho",
    "IcmpSendEcho2",
    "IcmpSendEcho2Ex",
    "InitializeCompartmentEntry",
    "InitializeFlVirtualInterfaceEntry",
    "InitializeIpForwardEntry",
    "InitializeIpInterfaceEntry",
    "InitializeUnicastIpAddressEntry",
    "InternalCleanupPersistentStore",
    "InternalCreateAnycastIpAddressEntry",
    "InternalCreateIpForwardEntry",
    "InternalCreateIpForwardEntry2",
    "InternalCreateIpNetEntry",
    "InternalCreateIpNetEntry2",
    "InternalCreateOrRefIpForwardEntry2",
    "InternalCreateUnicastIpAddressEntry",
    "InternalDeleteAnycastIpAddressEntry",
    "InternalDeleteIpForwardEntry",
    "InternalDeleteIpForwardEntry2",
    "InternalDeleteIpNetEntry",
    "InternalDeleteIpNetEntry2",
    "InternalDeleteUnicastIpAddressEntry",
    "InternalFindInterfaceByAddress",
    "InternalGetAnycastIpAddressEntry",
    "InternalGetAnycastIpAddressTable",
    "InternalGetBoundTcp6EndpointTable",
    "InternalGetBoundTcpEndpointTable",
    "InternalGetForwardIpTable2",
    "InternalGetIPPhysicalInterfaceForDestination",
    "InternalGetIfEntry2",
    "InternalGetIfTable",
    "InternalGetIfTable2",
    "InternalGetIpAddrTable",
    "InternalGetIpForwardEntry2",
    "InternalGetIpForwardTable",
    "InternalGetIpInterfaceEntry",
    "InternalGetIpInterfaceTable",
    "InternalGetIpNetEntry2",
    "InternalGetIpNetTable",
    "InternalGetIpNetTable2",
    "InternalGetMulticastIpAddressEntry",
    "InternalGetMulticastIpAddressTable",
    "InternalGetRtcSlotInformation",
    "InternalGetTcp6Table2",
    "InternalGetTcp6TableWithOwnerModule",
    "InternalGetTcp6TableWithOwnerPid",
    "InternalGetTcpDynamicPortRange",
    "InternalGetTcpTable",
    "InternalGetTcpTable2",
    "InternalGetTcpTableEx",
    "InternalGetTcpTableWithOwnerModule",
    "InternalGetTcpTableWithOwnerPid",
    "InternalGetTunnelPhysicalAdapter",
    "InternalGetUdp6Table2",
    "InternalGetUdp6TableWithOwnerModule",
    "InternalGetUdp6TableWithOwnerPid",
    "InternalGetUdpDynamicPortRange",
    "InternalGetUdpTable",
    "InternalGetUdpTable2",
    "InternalGetUdpTableEx",
    "InternalGetUdpTableWithOwnerModule",
    "InternalGetUdpTableWithOwnerPid",
    "InternalGetUnicastIpAddressEntry",
    "InternalGetUnicastIpAddressTable",
    "InternalIcmpCreateFileEx",
    "InternalSetIfEntry",
    "InternalSetIpForwardEntry",
    "InternalSetIpForwardEntry2",
    "InternalSetIpInterfaceEntry",
    "InternalSetIpNetEntry",
    "InternalSetIpNetEntry2",
    "InternalSetIpStats",
    "InternalSetTcpDynamicPortRange",
    "InternalSetTcpEntry",
    "InternalSetTeredoPort",
    "InternalSetUdpDynamicPortRange",
    "InternalSetUnicastIpAddressEntry",
    "IpReleaseAddress",
    "IpRenewAddress",
    "LookupPersistentTcpPortReservation",
    "LookupPersistentUdpPortReservation",
    "NTPTimeToNTFileTime",
    "NTTimeToNTPTime",
    "NhGetGuidFromInterfaceName",
    "NhGetInterfaceDescriptionFromGuid",
    "NhGetInterfaceNameFromDeviceGuid",
    "NhGetInterfaceNameFromGuid",
    "NhpAllocateAndGetInterfaceInfoFromStack",
    "NotifyAddrChange",
    "NotifyCompartmentChange",
    "NotifyIfTimestampConfigChange",
    "NotifyIpInterfaceChange",
    "NotifyNetworkConnectivityHintChange",
    "NotifyRouteChange",
    "NotifyRouteChange2",
    "NotifyStableUnicastIpAddressTable",
    "NotifyTeredoPortChange",
    "NotifyUnicastIpAddressChange",
    "OpenCompartment",
    "ParseNetworkString",
    "RegisterInterfaceTimestampConfigChange",
    "ResolveIpNetEntry2",
    "ResolveNeighbor",
    "RestoreMediaSense",
    "SendARP",
    "SetAdapterIpAddress",
    "SetCurrentThreadCompartmentId",
    "SetCurrentThreadCompartmentScope",
    "SetDnsSettings",
    "SetFlVirtualInterface",
    "SetIfEntry",
    "SetInterfaceDnsSettings",
    "SetIpForwardEntry",
    "SetIpForwardEntry2",
    "SetIpInterfaceEntry",
    "SetIpNetEntry",
    "SetIpNetEntry2",
    "SetIpStatistics",
    "SetIpStatisticsEx",
    "SetIpTTL",
    "SetJobCompartmentId",
    "SetNetworkInformation",
    "SetPerTcp6ConnectionEStats",
    "SetPerTcp6ConnectionStats",
    "SetPerTcpConnectionEStats",
    "SetPerTcpConnectionStats",
    "SetSessionCompartmentId",
    "SetTcpEntry",
    "SetUnicastIpAddressEntry",
    "UnenableRouter",
    "UnregisterInterfaceTimestampConfigChange",
    "_PfAddFiltersToInterface@24",
    "_PfAddGlobalFilterToInterface@8",
    "_PfBindInterfaceToIPAddress@12",
    "_PfBindInterfaceToIndex@16",
    "_PfCreateInterface@24",
    "_PfDeleteInterface@4",
    "_PfDeleteLog@0",
    "_PfGetInterfaceStatistics@16",
    "_PfMakeLog@4",
    "_PfRebindFilters@8",
    "_PfRemoveFilterHandles@12",
    "_PfRemoveFiltersFromInterface@20",
    "_PfRemoveGlobalFilterFromInterface@8",
    "_PfSetLogBuffer@28",
    "_PfTestPacket@20",
    "_PfUnBindInterface@4",
    "do_echo_rep",
    "do_echo_req",
    "if_indextoname",
    "if_nametoindex",
    "register_icmp",
};
static void* g_realIphlpapiFns[kIphlpapiExportCount] = {};
static void __cdecl EnsureRealIphlpapiLoaded();
static void* __cdecl ResolveIphlpapiSlot(size_t idx) {
    if (!g_realIphlpapiFns[idx]) {
        EnsureRealIphlpapiLoaded();
    }
    return g_realIphlpapiFns[idx];
}
extern "C" {
__declspec(naked) void _gh_fwd_1() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 0]
        test eax, eax
        jnz ready_1
        push 0
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_1
    ready_1:
        jmp eax
    fail_1:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_2() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 4]
        test eax, eax
        jnz ready_2
        push 1
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_2
    ready_2:
        jmp eax
    fail_2:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_3() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 8]
        test eax, eax
        jnz ready_3
        push 2
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_3
    ready_3:
        jmp eax
    fail_3:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_4() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 12]
        test eax, eax
        jnz ready_4
        push 3
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_4
    ready_4:
        jmp eax
    fail_4:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_5() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 16]
        test eax, eax
        jnz ready_5
        push 4
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_5
    ready_5:
        jmp eax
    fail_5:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_6() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 20]
        test eax, eax
        jnz ready_6
        push 5
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_6
    ready_6:
        jmp eax
    fail_6:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_7() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 24]
        test eax, eax
        jnz ready_7
        push 6
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_7
    ready_7:
        jmp eax
    fail_7:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_8() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 28]
        test eax, eax
        jnz ready_8
        push 7
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_8
    ready_8:
        jmp eax
    fail_8:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_9() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 32]
        test eax, eax
        jnz ready_9
        push 8
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_9
    ready_9:
        jmp eax
    fail_9:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_10() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 36]
        test eax, eax
        jnz ready_10
        push 9
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_10
    ready_10:
        jmp eax
    fail_10:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_11() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 40]
        test eax, eax
        jnz ready_11
        push 10
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_11
    ready_11:
        jmp eax
    fail_11:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_12() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 44]
        test eax, eax
        jnz ready_12
        push 11
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_12
    ready_12:
        jmp eax
    fail_12:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_13() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 48]
        test eax, eax
        jnz ready_13
        push 12
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_13
    ready_13:
        jmp eax
    fail_13:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_14() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 52]
        test eax, eax
        jnz ready_14
        push 13
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_14
    ready_14:
        jmp eax
    fail_14:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_15() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 56]
        test eax, eax
        jnz ready_15
        push 14
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_15
    ready_15:
        jmp eax
    fail_15:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_16() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 60]
        test eax, eax
        jnz ready_16
        push 15
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_16
    ready_16:
        jmp eax
    fail_16:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_17() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 64]
        test eax, eax
        jnz ready_17
        push 16
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_17
    ready_17:
        jmp eax
    fail_17:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_18() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 68]
        test eax, eax
        jnz ready_18
        push 17
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_18
    ready_18:
        jmp eax
    fail_18:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_19() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 72]
        test eax, eax
        jnz ready_19
        push 18
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_19
    ready_19:
        jmp eax
    fail_19:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_20() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 76]
        test eax, eax
        jnz ready_20
        push 19
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_20
    ready_20:
        jmp eax
    fail_20:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_21() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 80]
        test eax, eax
        jnz ready_21
        push 20
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_21
    ready_21:
        jmp eax
    fail_21:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_22() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 84]
        test eax, eax
        jnz ready_22
        push 21
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_22
    ready_22:
        jmp eax
    fail_22:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_23() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 88]
        test eax, eax
        jnz ready_23
        push 22
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_23
    ready_23:
        jmp eax
    fail_23:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_24() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 92]
        test eax, eax
        jnz ready_24
        push 23
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_24
    ready_24:
        jmp eax
    fail_24:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_25() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 96]
        test eax, eax
        jnz ready_25
        push 24
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_25
    ready_25:
        jmp eax
    fail_25:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_26() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 100]
        test eax, eax
        jnz ready_26
        push 25
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_26
    ready_26:
        jmp eax
    fail_26:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_27() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 104]
        test eax, eax
        jnz ready_27
        push 26
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_27
    ready_27:
        jmp eax
    fail_27:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_28() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 108]
        test eax, eax
        jnz ready_28
        push 27
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_28
    ready_28:
        jmp eax
    fail_28:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_29() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 112]
        test eax, eax
        jnz ready_29
        push 28
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_29
    ready_29:
        jmp eax
    fail_29:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_30() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 116]
        test eax, eax
        jnz ready_30
        push 29
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_30
    ready_30:
        jmp eax
    fail_30:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_31() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 120]
        test eax, eax
        jnz ready_31
        push 30
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_31
    ready_31:
        jmp eax
    fail_31:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_32() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 124]
        test eax, eax
        jnz ready_32
        push 31
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_32
    ready_32:
        jmp eax
    fail_32:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_33() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 128]
        test eax, eax
        jnz ready_33
        push 32
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_33
    ready_33:
        jmp eax
    fail_33:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_34() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 132]
        test eax, eax
        jnz ready_34
        push 33
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_34
    ready_34:
        jmp eax
    fail_34:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_35() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 136]
        test eax, eax
        jnz ready_35
        push 34
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_35
    ready_35:
        jmp eax
    fail_35:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_36() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 140]
        test eax, eax
        jnz ready_36
        push 35
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_36
    ready_36:
        jmp eax
    fail_36:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_37() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 144]
        test eax, eax
        jnz ready_37
        push 36
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_37
    ready_37:
        jmp eax
    fail_37:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_38() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 148]
        test eax, eax
        jnz ready_38
        push 37
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_38
    ready_38:
        jmp eax
    fail_38:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_40() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 152]
        test eax, eax
        jnz ready_40
        push 38
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_40
    ready_40:
        jmp eax
    fail_40:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_39() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 156]
        test eax, eax
        jnz ready_39
        push 39
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_39
    ready_39:
        jmp eax
    fail_39:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_42() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 160]
        test eax, eax
        jnz ready_42
        push 40
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_42
    ready_42:
        jmp eax
    fail_42:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_41() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 164]
        test eax, eax
        jnz ready_41
        push 41
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_41
    ready_41:
        jmp eax
    fail_41:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_43() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 168]
        test eax, eax
        jnz ready_43
        push 42
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_43
    ready_43:
        jmp eax
    fail_43:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_44() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 172]
        test eax, eax
        jnz ready_44
        push 43
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_44
    ready_44:
        jmp eax
    fail_44:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_45() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 176]
        test eax, eax
        jnz ready_45
        push 44
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_45
    ready_45:
        jmp eax
    fail_45:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_46() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 180]
        test eax, eax
        jnz ready_46
        push 45
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_46
    ready_46:
        jmp eax
    fail_46:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_47() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 184]
        test eax, eax
        jnz ready_47
        push 46
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_47
    ready_47:
        jmp eax
    fail_47:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_48() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 188]
        test eax, eax
        jnz ready_48
        push 47
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_48
    ready_48:
        jmp eax
    fail_48:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_49() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 192]
        test eax, eax
        jnz ready_49
        push 48
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_49
    ready_49:
        jmp eax
    fail_49:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_50() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 196]
        test eax, eax
        jnz ready_50
        push 49
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_50
    ready_50:
        jmp eax
    fail_50:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_51() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 200]
        test eax, eax
        jnz ready_51
        push 50
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_51
    ready_51:
        jmp eax
    fail_51:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_53() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 204]
        test eax, eax
        jnz ready_53
        push 51
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_53
    ready_53:
        jmp eax
    fail_53:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_52() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 208]
        test eax, eax
        jnz ready_52
        push 52
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_52
    ready_52:
        jmp eax
    fail_52:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_55() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 212]
        test eax, eax
        jnz ready_55
        push 53
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_55
    ready_55:
        jmp eax
    fail_55:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_54() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 216]
        test eax, eax
        jnz ready_54
        push 54
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_54
    ready_54:
        jmp eax
    fail_54:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_56() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 220]
        test eax, eax
        jnz ready_56
        push 55
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_56
    ready_56:
        jmp eax
    fail_56:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_57() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 224]
        test eax, eax
        jnz ready_57
        push 56
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_57
    ready_57:
        jmp eax
    fail_57:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_58() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 228]
        test eax, eax
        jnz ready_58
        push 57
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_58
    ready_58:
        jmp eax
    fail_58:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_59() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 232]
        test eax, eax
        jnz ready_59
        push 58
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_59
    ready_59:
        jmp eax
    fail_59:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_60() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 236]
        test eax, eax
        jnz ready_60
        push 59
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_60
    ready_60:
        jmp eax
    fail_60:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_61() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 240]
        test eax, eax
        jnz ready_61
        push 60
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_61
    ready_61:
        jmp eax
    fail_61:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_63() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 244]
        test eax, eax
        jnz ready_63
        push 61
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_63
    ready_63:
        jmp eax
    fail_63:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_62() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 248]
        test eax, eax
        jnz ready_62
        push 62
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_62
    ready_62:
        jmp eax
    fail_62:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_64() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 252]
        test eax, eax
        jnz ready_64
        push 63
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_64
    ready_64:
        jmp eax
    fail_64:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_65() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 256]
        test eax, eax
        jnz ready_65
        push 64
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_65
    ready_65:
        jmp eax
    fail_65:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_66() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 260]
        test eax, eax
        jnz ready_66
        push 65
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_66
    ready_66:
        jmp eax
    fail_66:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_67() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 264]
        test eax, eax
        jnz ready_67
        push 66
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_67
    ready_67:
        jmp eax
    fail_67:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_68() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 268]
        test eax, eax
        jnz ready_68
        push 67
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_68
    ready_68:
        jmp eax
    fail_68:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_69() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 272]
        test eax, eax
        jnz ready_69
        push 68
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_69
    ready_69:
        jmp eax
    fail_69:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_70() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 276]
        test eax, eax
        jnz ready_70
        push 69
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_70
    ready_70:
        jmp eax
    fail_70:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_71() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 280]
        test eax, eax
        jnz ready_71
        push 70
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_71
    ready_71:
        jmp eax
    fail_71:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_72() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 284]
        test eax, eax
        jnz ready_72
        push 71
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_72
    ready_72:
        jmp eax
    fail_72:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_73() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 288]
        test eax, eax
        jnz ready_73
        push 72
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_73
    ready_73:
        jmp eax
    fail_73:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_74() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 292]
        test eax, eax
        jnz ready_74
        push 73
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_74
    ready_74:
        jmp eax
    fail_74:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_75() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 296]
        test eax, eax
        jnz ready_75
        push 74
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_75
    ready_75:
        jmp eax
    fail_75:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_77() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 300]
        test eax, eax
        jnz ready_77
        push 75
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_77
    ready_77:
        jmp eax
    fail_77:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_76() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 304]
        test eax, eax
        jnz ready_76
        push 76
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_76
    ready_76:
        jmp eax
    fail_76:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_78() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 308]
        test eax, eax
        jnz ready_78
        push 77
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_78
    ready_78:
        jmp eax
    fail_78:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_79() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 312]
        test eax, eax
        jnz ready_79
        push 78
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_79
    ready_79:
        jmp eax
    fail_79:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_80() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 316]
        test eax, eax
        jnz ready_80
        push 79
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_80
    ready_80:
        jmp eax
    fail_80:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_81() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 320]
        test eax, eax
        jnz ready_81
        push 80
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_81
    ready_81:
        jmp eax
    fail_81:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_82() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 324]
        test eax, eax
        jnz ready_82
        push 81
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_82
    ready_82:
        jmp eax
    fail_82:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_83() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 328]
        test eax, eax
        jnz ready_83
        push 82
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_83
    ready_83:
        jmp eax
    fail_83:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_84() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 332]
        test eax, eax
        jnz ready_84
        push 83
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_84
    ready_84:
        jmp eax
    fail_84:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_85() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 336]
        test eax, eax
        jnz ready_85
        push 84
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_85
    ready_85:
        jmp eax
    fail_85:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_86() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 340]
        test eax, eax
        jnz ready_86
        push 85
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_86
    ready_86:
        jmp eax
    fail_86:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_87() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 344]
        test eax, eax
        jnz ready_87
        push 86
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_87
    ready_87:
        jmp eax
    fail_87:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_88() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 348]
        test eax, eax
        jnz ready_88
        push 87
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_88
    ready_88:
        jmp eax
    fail_88:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_91() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 352]
        test eax, eax
        jnz ready_91
        push 88
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_91
    ready_91:
        jmp eax
    fail_91:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_89() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 356]
        test eax, eax
        jnz ready_89
        push 89
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_89
    ready_89:
        jmp eax
    fail_89:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_90() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 360]
        test eax, eax
        jnz ready_90
        push 90
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_90
    ready_90:
        jmp eax
    fail_90:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_92() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 364]
        test eax, eax
        jnz ready_92
        push 91
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_92
    ready_92:
        jmp eax
    fail_92:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_95() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 368]
        test eax, eax
        jnz ready_95
        push 92
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_95
    ready_95:
        jmp eax
    fail_95:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_93() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 372]
        test eax, eax
        jnz ready_93
        push 93
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_93
    ready_93:
        jmp eax
    fail_93:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_94() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 376]
        test eax, eax
        jnz ready_94
        push 94
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_94
    ready_94:
        jmp eax
    fail_94:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_96() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 380]
        test eax, eax
        jnz ready_96
        push 95
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_96
    ready_96:
        jmp eax
    fail_96:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_97() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 384]
        test eax, eax
        jnz ready_97
        push 96
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_97
    ready_97:
        jmp eax
    fail_97:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_98() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 388]
        test eax, eax
        jnz ready_98
        push 97
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_98
    ready_98:
        jmp eax
    fail_98:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_99() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 392]
        test eax, eax
        jnz ready_99
        push 98
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_99
    ready_99:
        jmp eax
    fail_99:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_100() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 396]
        test eax, eax
        jnz ready_100
        push 99
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_100
    ready_100:
        jmp eax
    fail_100:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_101() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 400]
        test eax, eax
        jnz ready_101
        push 100
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_101
    ready_101:
        jmp eax
    fail_101:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_102() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 404]
        test eax, eax
        jnz ready_102
        push 101
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_102
    ready_102:
        jmp eax
    fail_102:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_103() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 408]
        test eax, eax
        jnz ready_103
        push 102
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_103
    ready_103:
        jmp eax
    fail_103:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_104() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 412]
        test eax, eax
        jnz ready_104
        push 103
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_104
    ready_104:
        jmp eax
    fail_104:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_105() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 416]
        test eax, eax
        jnz ready_105
        push 104
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_105
    ready_105:
        jmp eax
    fail_105:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_106() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 420]
        test eax, eax
        jnz ready_106
        push 105
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_106
    ready_106:
        jmp eax
    fail_106:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_108() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 424]
        test eax, eax
        jnz ready_108
        push 106
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_108
    ready_108:
        jmp eax
    fail_108:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_107() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 428]
        test eax, eax
        jnz ready_107
        push 107
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_107
    ready_107:
        jmp eax
    fail_107:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_109() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 432]
        test eax, eax
        jnz ready_109
        push 108
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_109
    ready_109:
        jmp eax
    fail_109:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_110() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 436]
        test eax, eax
        jnz ready_110
        push 109
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_110
    ready_110:
        jmp eax
    fail_110:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_111() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 440]
        test eax, eax
        jnz ready_111
        push 110
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_111
    ready_111:
        jmp eax
    fail_111:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_113() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 444]
        test eax, eax
        jnz ready_113
        push 111
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_113
    ready_113:
        jmp eax
    fail_113:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_112() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 448]
        test eax, eax
        jnz ready_112
        push 112
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_112
    ready_112:
        jmp eax
    fail_112:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_114() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 452]
        test eax, eax
        jnz ready_114
        push 113
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_114
    ready_114:
        jmp eax
    fail_114:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_115() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 456]
        test eax, eax
        jnz ready_115
        push 114
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_115
    ready_115:
        jmp eax
    fail_115:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_116() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 460]
        test eax, eax
        jnz ready_116
        push 115
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_116
    ready_116:
        jmp eax
    fail_116:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_117() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 464]
        test eax, eax
        jnz ready_117
        push 116
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_117
    ready_117:
        jmp eax
    fail_117:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_118() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 468]
        test eax, eax
        jnz ready_118
        push 117
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_118
    ready_118:
        jmp eax
    fail_118:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_119() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 472]
        test eax, eax
        jnz ready_119
        push 118
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_119
    ready_119:
        jmp eax
    fail_119:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_120() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 476]
        test eax, eax
        jnz ready_120
        push 119
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_120
    ready_120:
        jmp eax
    fail_120:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_121() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 480]
        test eax, eax
        jnz ready_121
        push 120
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_121
    ready_121:
        jmp eax
    fail_121:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_122() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 484]
        test eax, eax
        jnz ready_122
        push 121
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_122
    ready_122:
        jmp eax
    fail_122:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_123() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 488]
        test eax, eax
        jnz ready_123
        push 122
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_123
    ready_123:
        jmp eax
    fail_123:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_124() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 492]
        test eax, eax
        jnz ready_124
        push 123
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_124
    ready_124:
        jmp eax
    fail_124:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_125() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 496]
        test eax, eax
        jnz ready_125
        push 124
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_125
    ready_125:
        jmp eax
    fail_125:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_126() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 500]
        test eax, eax
        jnz ready_126
        push 125
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_126
    ready_126:
        jmp eax
    fail_126:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_127() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 504]
        test eax, eax
        jnz ready_127
        push 126
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_127
    ready_127:
        jmp eax
    fail_127:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_128() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 508]
        test eax, eax
        jnz ready_128
        push 127
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_128
    ready_128:
        jmp eax
    fail_128:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_129() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 512]
        test eax, eax
        jnz ready_129
        push 128
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_129
    ready_129:
        jmp eax
    fail_129:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_130() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 516]
        test eax, eax
        jnz ready_130
        push 129
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_130
    ready_130:
        jmp eax
    fail_130:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_131() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 520]
        test eax, eax
        jnz ready_131
        push 130
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_131
    ready_131:
        jmp eax
    fail_131:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_132() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 524]
        test eax, eax
        jnz ready_132
        push 131
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_132
    ready_132:
        jmp eax
    fail_132:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_133() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 528]
        test eax, eax
        jnz ready_133
        push 132
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_133
    ready_133:
        jmp eax
    fail_133:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_134() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 532]
        test eax, eax
        jnz ready_134
        push 133
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_134
    ready_134:
        jmp eax
    fail_134:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_135() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 536]
        test eax, eax
        jnz ready_135
        push 134
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_135
    ready_135:
        jmp eax
    fail_135:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_136() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 540]
        test eax, eax
        jnz ready_136
        push 135
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_136
    ready_136:
        jmp eax
    fail_136:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_137() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 544]
        test eax, eax
        jnz ready_137
        push 136
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_137
    ready_137:
        jmp eax
    fail_137:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_138() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 548]
        test eax, eax
        jnz ready_138
        push 137
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_138
    ready_138:
        jmp eax
    fail_138:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_140() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 552]
        test eax, eax
        jnz ready_140
        push 138
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_140
    ready_140:
        jmp eax
    fail_140:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_139() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 556]
        test eax, eax
        jnz ready_139
        push 139
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_139
    ready_139:
        jmp eax
    fail_139:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_141() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 560]
        test eax, eax
        jnz ready_141
        push 140
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_141
    ready_141:
        jmp eax
    fail_141:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_143() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 564]
        test eax, eax
        jnz ready_143
        push 141
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_143
    ready_143:
        jmp eax
    fail_143:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_142() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 568]
        test eax, eax
        jnz ready_142
        push 142
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_142
    ready_142:
        jmp eax
    fail_142:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_145() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 572]
        test eax, eax
        jnz ready_145
        push 143
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_145
    ready_145:
        jmp eax
    fail_145:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_144() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 576]
        test eax, eax
        jnz ready_144
        push 144
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_144
    ready_144:
        jmp eax
    fail_144:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_146() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 580]
        test eax, eax
        jnz ready_146
        push 145
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_146
    ready_146:
        jmp eax
    fail_146:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_147() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 584]
        test eax, eax
        jnz ready_147
        push 146
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_147
    ready_147:
        jmp eax
    fail_147:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_148() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 588]
        test eax, eax
        jnz ready_148
        push 147
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_148
    ready_148:
        jmp eax
    fail_148:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_150() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 592]
        test eax, eax
        jnz ready_150
        push 148
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_150
    ready_150:
        jmp eax
    fail_150:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_149() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 596]
        test eax, eax
        jnz ready_149
        push 149
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_149
    ready_149:
        jmp eax
    fail_149:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_151() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 600]
        test eax, eax
        jnz ready_151
        push 150
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_151
    ready_151:
        jmp eax
    fail_151:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_152() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 604]
        test eax, eax
        jnz ready_152
        push 151
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_152
    ready_152:
        jmp eax
    fail_152:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_153() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 608]
        test eax, eax
        jnz ready_153
        push 152
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_153
    ready_153:
        jmp eax
    fail_153:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_154() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 612]
        test eax, eax
        jnz ready_154
        push 153
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_154
    ready_154:
        jmp eax
    fail_154:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_155() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 616]
        test eax, eax
        jnz ready_155
        push 154
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_155
    ready_155:
        jmp eax
    fail_155:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_156() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 620]
        test eax, eax
        jnz ready_156
        push 155
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_156
    ready_156:
        jmp eax
    fail_156:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_157() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 624]
        test eax, eax
        jnz ready_157
        push 156
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_157
    ready_157:
        jmp eax
    fail_157:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_158() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 628]
        test eax, eax
        jnz ready_158
        push 157
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_158
    ready_158:
        jmp eax
    fail_158:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_159() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 632]
        test eax, eax
        jnz ready_159
        push 158
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_159
    ready_159:
        jmp eax
    fail_159:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_160() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 636]
        test eax, eax
        jnz ready_160
        push 159
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_160
    ready_160:
        jmp eax
    fail_160:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_161() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 640]
        test eax, eax
        jnz ready_161
        push 160
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_161
    ready_161:
        jmp eax
    fail_161:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_164() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 644]
        test eax, eax
        jnz ready_164
        push 161
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_164
    ready_164:
        jmp eax
    fail_164:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_162() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 648]
        test eax, eax
        jnz ready_162
        push 162
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_162
    ready_162:
        jmp eax
    fail_162:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_163() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 652]
        test eax, eax
        jnz ready_163
        push 163
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_163
    ready_163:
        jmp eax
    fail_163:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_165() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 656]
        test eax, eax
        jnz ready_165
        push 164
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_165
    ready_165:
        jmp eax
    fail_165:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_166() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 660]
        test eax, eax
        jnz ready_166
        push 165
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_166
    ready_166:
        jmp eax
    fail_166:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_167() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 664]
        test eax, eax
        jnz ready_167
        push 166
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_167
    ready_167:
        jmp eax
    fail_167:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_168() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 668]
        test eax, eax
        jnz ready_168
        push 167
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_168
    ready_168:
        jmp eax
    fail_168:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_169() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 672]
        test eax, eax
        jnz ready_169
        push 168
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_169
    ready_169:
        jmp eax
    fail_169:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_170() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 676]
        test eax, eax
        jnz ready_170
        push 169
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_170
    ready_170:
        jmp eax
    fail_170:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_171() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 680]
        test eax, eax
        jnz ready_171
        push 170
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_171
    ready_171:
        jmp eax
    fail_171:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_173() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 684]
        test eax, eax
        jnz ready_173
        push 171
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_173
    ready_173:
        jmp eax
    fail_173:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_172() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 688]
        test eax, eax
        jnz ready_172
        push 172
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_172
    ready_172:
        jmp eax
    fail_172:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_175() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 692]
        test eax, eax
        jnz ready_175
        push 173
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_175
    ready_175:
        jmp eax
    fail_175:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_174() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 696]
        test eax, eax
        jnz ready_174
        push 174
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_174
    ready_174:
        jmp eax
    fail_174:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_176() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 700]
        test eax, eax
        jnz ready_176
        push 175
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_176
    ready_176:
        jmp eax
    fail_176:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_177() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 704]
        test eax, eax
        jnz ready_177
        push 176
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_177
    ready_177:
        jmp eax
    fail_177:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_178() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 708]
        test eax, eax
        jnz ready_178
        push 177
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_178
    ready_178:
        jmp eax
    fail_178:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_180() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 712]
        test eax, eax
        jnz ready_180
        push 178
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_180
    ready_180:
        jmp eax
    fail_180:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_179() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 716]
        test eax, eax
        jnz ready_179
        push 179
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_179
    ready_179:
        jmp eax
    fail_179:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_182() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 720]
        test eax, eax
        jnz ready_182
        push 180
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_182
    ready_182:
        jmp eax
    fail_182:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_181() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 724]
        test eax, eax
        jnz ready_181
        push 181
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_181
    ready_181:
        jmp eax
    fail_181:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_183() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 728]
        test eax, eax
        jnz ready_183
        push 182
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_183
    ready_183:
        jmp eax
    fail_183:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_184() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 732]
        test eax, eax
        jnz ready_184
        push 183
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_184
    ready_184:
        jmp eax
    fail_184:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_185() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 736]
        test eax, eax
        jnz ready_185
        push 184
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_185
    ready_185:
        jmp eax
    fail_185:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_186() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 740]
        test eax, eax
        jnz ready_186
        push 185
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_186
    ready_186:
        jmp eax
    fail_186:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_187() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 744]
        test eax, eax
        jnz ready_187
        push 186
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_187
    ready_187:
        jmp eax
    fail_187:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_188() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 748]
        test eax, eax
        jnz ready_188
        push 187
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_188
    ready_188:
        jmp eax
    fail_188:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_189() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 752]
        test eax, eax
        jnz ready_189
        push 188
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_189
    ready_189:
        jmp eax
    fail_189:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_190() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 756]
        test eax, eax
        jnz ready_190
        push 189
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_190
    ready_190:
        jmp eax
    fail_190:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_191() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 760]
        test eax, eax
        jnz ready_191
        push 190
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_191
    ready_191:
        jmp eax
    fail_191:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_193() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 764]
        test eax, eax
        jnz ready_193
        push 191
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_193
    ready_193:
        jmp eax
    fail_193:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_192() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 768]
        test eax, eax
        jnz ready_192
        push 192
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_192
    ready_192:
        jmp eax
    fail_192:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_194() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 772]
        test eax, eax
        jnz ready_194
        push 193
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_194
    ready_194:
        jmp eax
    fail_194:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_195() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 776]
        test eax, eax
        jnz ready_195
        push 194
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_195
    ready_195:
        jmp eax
    fail_195:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_196() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 780]
        test eax, eax
        jnz ready_196
        push 195
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_196
    ready_196:
        jmp eax
    fail_196:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_197() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 784]
        test eax, eax
        jnz ready_197
        push 196
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_197
    ready_197:
        jmp eax
    fail_197:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_198() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 788]
        test eax, eax
        jnz ready_198
        push 197
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_198
    ready_198:
        jmp eax
    fail_198:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_199() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 792]
        test eax, eax
        jnz ready_199
        push 198
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_199
    ready_199:
        jmp eax
    fail_199:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_201() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 796]
        test eax, eax
        jnz ready_201
        push 199
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_201
    ready_201:
        jmp eax
    fail_201:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_200() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 800]
        test eax, eax
        jnz ready_200
        push 200
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_200
    ready_200:
        jmp eax
    fail_200:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_202() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 804]
        test eax, eax
        jnz ready_202
        push 201
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_202
    ready_202:
        jmp eax
    fail_202:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_203() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 808]
        test eax, eax
        jnz ready_203
        push 202
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_203
    ready_203:
        jmp eax
    fail_203:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_204() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 812]
        test eax, eax
        jnz ready_204
        push 203
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_204
    ready_204:
        jmp eax
    fail_204:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_205() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 816]
        test eax, eax
        jnz ready_205
        push 204
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_205
    ready_205:
        jmp eax
    fail_205:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_206() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 820]
        test eax, eax
        jnz ready_206
        push 205
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_206
    ready_206:
        jmp eax
    fail_206:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_207() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 824]
        test eax, eax
        jnz ready_207
        push 206
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_207
    ready_207:
        jmp eax
    fail_207:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_208() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 828]
        test eax, eax
        jnz ready_208
        push 207
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_208
    ready_208:
        jmp eax
    fail_208:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_210() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 832]
        test eax, eax
        jnz ready_210
        push 208
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_210
    ready_210:
        jmp eax
    fail_210:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_209() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 836]
        test eax, eax
        jnz ready_209
        push 209
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_209
    ready_209:
        jmp eax
    fail_209:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_211() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 840]
        test eax, eax
        jnz ready_211
        push 210
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_211
    ready_211:
        jmp eax
    fail_211:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_212() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 844]
        test eax, eax
        jnz ready_212
        push 211
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_212
    ready_212:
        jmp eax
    fail_212:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_213() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 848]
        test eax, eax
        jnz ready_213
        push 212
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_213
    ready_213:
        jmp eax
    fail_213:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_214() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 852]
        test eax, eax
        jnz ready_214
        push 213
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_214
    ready_214:
        jmp eax
    fail_214:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_215() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 856]
        test eax, eax
        jnz ready_215
        push 214
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_215
    ready_215:
        jmp eax
    fail_215:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_216() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 860]
        test eax, eax
        jnz ready_216
        push 215
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_216
    ready_216:
        jmp eax
    fail_216:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_217() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 864]
        test eax, eax
        jnz ready_217
        push 216
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_217
    ready_217:
        jmp eax
    fail_217:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_218() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 868]
        test eax, eax
        jnz ready_218
        push 217
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_218
    ready_218:
        jmp eax
    fail_218:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_220() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 872]
        test eax, eax
        jnz ready_220
        push 218
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_220
    ready_220:
        jmp eax
    fail_220:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_219() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 876]
        test eax, eax
        jnz ready_219
        push 219
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_219
    ready_219:
        jmp eax
    fail_219:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_221() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 880]
        test eax, eax
        jnz ready_221
        push 220
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_221
    ready_221:
        jmp eax
    fail_221:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_222() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 884]
        test eax, eax
        jnz ready_222
        push 221
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_222
    ready_222:
        jmp eax
    fail_222:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_223() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 888]
        test eax, eax
        jnz ready_223
        push 222
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_223
    ready_223:
        jmp eax
    fail_223:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_224() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 892]
        test eax, eax
        jnz ready_224
        push 223
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_224
    ready_224:
        jmp eax
    fail_224:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_225() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 896]
        test eax, eax
        jnz ready_225
        push 224
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_225
    ready_225:
        jmp eax
    fail_225:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_226() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 900]
        test eax, eax
        jnz ready_226
        push 225
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_226
    ready_226:
        jmp eax
    fail_226:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_227() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 904]
        test eax, eax
        jnz ready_227
        push 226
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_227
    ready_227:
        jmp eax
    fail_227:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_229() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 908]
        test eax, eax
        jnz ready_229
        push 227
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_229
    ready_229:
        jmp eax
    fail_229:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_228() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 912]
        test eax, eax
        jnz ready_228
        push 228
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_228
    ready_228:
        jmp eax
    fail_228:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_230() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 916]
        test eax, eax
        jnz ready_230
        push 229
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_230
    ready_230:
        jmp eax
    fail_230:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_232() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 920]
        test eax, eax
        jnz ready_232
        push 230
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_232
    ready_232:
        jmp eax
    fail_232:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_231() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 924]
        test eax, eax
        jnz ready_231
        push 231
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_231
    ready_231:
        jmp eax
    fail_231:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_233() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 928]
        test eax, eax
        jnz ready_233
        push 232
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_233
    ready_233:
        jmp eax
    fail_233:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_234() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 932]
        test eax, eax
        jnz ready_234
        push 233
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_234
    ready_234:
        jmp eax
    fail_234:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_235() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 936]
        test eax, eax
        jnz ready_235
        push 234
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_235
    ready_235:
        jmp eax
    fail_235:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_236() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 940]
        test eax, eax
        jnz ready_236
        push 235
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_236
    ready_236:
        jmp eax
    fail_236:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_237() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 944]
        test eax, eax
        jnz ready_237
        push 236
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_237
    ready_237:
        jmp eax
    fail_237:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_238() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 948]
        test eax, eax
        jnz ready_238
        push 237
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_238
    ready_238:
        jmp eax
    fail_238:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_239() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 952]
        test eax, eax
        jnz ready_239
        push 238
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_239
    ready_239:
        jmp eax
    fail_239:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_240() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 956]
        test eax, eax
        jnz ready_240
        push 239
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_240
    ready_240:
        jmp eax
    fail_240:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_241() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 960]
        test eax, eax
        jnz ready_241
        push 240
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_241
    ready_241:
        jmp eax
    fail_241:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_242() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 964]
        test eax, eax
        jnz ready_242
        push 241
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_242
    ready_242:
        jmp eax
    fail_242:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_243() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 968]
        test eax, eax
        jnz ready_243
        push 242
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_243
    ready_243:
        jmp eax
    fail_243:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_244() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 972]
        test eax, eax
        jnz ready_244
        push 243
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_244
    ready_244:
        jmp eax
    fail_244:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_245() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 976]
        test eax, eax
        jnz ready_245
        push 244
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_245
    ready_245:
        jmp eax
    fail_245:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_246() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 980]
        test eax, eax
        jnz ready_246
        push 245
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_246
    ready_246:
        jmp eax
    fail_246:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_247() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 984]
        test eax, eax
        jnz ready_247
        push 246
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_247
    ready_247:
        jmp eax
    fail_247:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_248() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 988]
        test eax, eax
        jnz ready_248
        push 247
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_248
    ready_248:
        jmp eax
    fail_248:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_249() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 992]
        test eax, eax
        jnz ready_249
        push 248
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_249
    ready_249:
        jmp eax
    fail_249:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_250() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 996]
        test eax, eax
        jnz ready_250
        push 249
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_250
    ready_250:
        jmp eax
    fail_250:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_251() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1000]
        test eax, eax
        jnz ready_251
        push 250
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_251
    ready_251:
        jmp eax
    fail_251:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_252() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1004]
        test eax, eax
        jnz ready_252
        push 251
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_252
    ready_252:
        jmp eax
    fail_252:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_253() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1008]
        test eax, eax
        jnz ready_253
        push 252
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_253
    ready_253:
        jmp eax
    fail_253:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_254() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1012]
        test eax, eax
        jnz ready_254
        push 253
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_254
    ready_254:
        jmp eax
    fail_254:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_256() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1016]
        test eax, eax
        jnz ready_256
        push 254
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_256
    ready_256:
        jmp eax
    fail_256:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_255() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1020]
        test eax, eax
        jnz ready_255
        push 255
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_255
    ready_255:
        jmp eax
    fail_255:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_257() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1024]
        test eax, eax
        jnz ready_257
        push 256
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_257
    ready_257:
        jmp eax
    fail_257:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_258() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1028]
        test eax, eax
        jnz ready_258
        push 257
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_258
    ready_258:
        jmp eax
    fail_258:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_259() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1032]
        test eax, eax
        jnz ready_259
        push 258
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_259
    ready_259:
        jmp eax
    fail_259:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_260() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1036]
        test eax, eax
        jnz ready_260
        push 259
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_260
    ready_260:
        jmp eax
    fail_260:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_261() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1040]
        test eax, eax
        jnz ready_261
        push 260
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_261
    ready_261:
        jmp eax
    fail_261:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_278() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1044]
        test eax, eax
        jnz ready_278
        push 261
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_278
    ready_278:
        jmp eax
    fail_278:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_279() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1048]
        test eax, eax
        jnz ready_279
        push 262
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_279
    ready_279:
        jmp eax
    fail_279:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_280() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1052]
        test eax, eax
        jnz ready_280
        push 263
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_280
    ready_280:
        jmp eax
    fail_280:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_281() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1056]
        test eax, eax
        jnz ready_281
        push 264
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_281
    ready_281:
        jmp eax
    fail_281:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_282() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1060]
        test eax, eax
        jnz ready_282
        push 265
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_282
    ready_282:
        jmp eax
    fail_282:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_283() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1064]
        test eax, eax
        jnz ready_283
        push 266
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_283
    ready_283:
        jmp eax
    fail_283:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_284() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1068]
        test eax, eax
        jnz ready_284
        push 267
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_284
    ready_284:
        jmp eax
    fail_284:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_285() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1072]
        test eax, eax
        jnz ready_285
        push 268
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_285
    ready_285:
        jmp eax
    fail_285:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_286() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1076]
        test eax, eax
        jnz ready_286
        push 269
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_286
    ready_286:
        jmp eax
    fail_286:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_287() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1080]
        test eax, eax
        jnz ready_287
        push 270
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_287
    ready_287:
        jmp eax
    fail_287:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_288() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1084]
        test eax, eax
        jnz ready_288
        push 271
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_288
    ready_288:
        jmp eax
    fail_288:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_289() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1088]
        test eax, eax
        jnz ready_289
        push 272
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_289
    ready_289:
        jmp eax
    fail_289:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_291() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1092]
        test eax, eax
        jnz ready_291
        push 273
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_291
    ready_291:
        jmp eax
    fail_291:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_290() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1096]
        test eax, eax
        jnz ready_290
        push 274
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_290
    ready_290:
        jmp eax
    fail_290:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_292() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1100]
        test eax, eax
        jnz ready_292
        push 275
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_292
    ready_292:
        jmp eax
    fail_292:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_294() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1104]
        test eax, eax
        jnz ready_294
        push 276
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_294
    ready_294:
        jmp eax
    fail_294:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_293() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1108]
        test eax, eax
        jnz ready_293
        push 277
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_293
    ready_293:
        jmp eax
    fail_293:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_295() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1112]
        test eax, eax
        jnz ready_295
        push 278
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_295
    ready_295:
        jmp eax
    fail_295:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_296() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1116]
        test eax, eax
        jnz ready_296
        push 279
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_296
    ready_296:
        jmp eax
    fail_296:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_297() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1120]
        test eax, eax
        jnz ready_297
        push 280
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_297
    ready_297:
        jmp eax
    fail_297:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_298() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1124]
        test eax, eax
        jnz ready_298
        push 281
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_298
    ready_298:
        jmp eax
    fail_298:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_299() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1128]
        test eax, eax
        jnz ready_299
        push 282
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_299
    ready_299:
        jmp eax
    fail_299:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_300() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1132]
        test eax, eax
        jnz ready_300
        push 283
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_300
    ready_300:
        jmp eax
    fail_300:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_301() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1136]
        test eax, eax
        jnz ready_301
        push 284
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_301
    ready_301:
        jmp eax
    fail_301:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_302() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1140]
        test eax, eax
        jnz ready_302
        push 285
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_302
    ready_302:
        jmp eax
    fail_302:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_303() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1144]
        test eax, eax
        jnz ready_303
        push 286
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_303
    ready_303:
        jmp eax
    fail_303:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_304() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1148]
        test eax, eax
        jnz ready_304
        push 287
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_304
    ready_304:
        jmp eax
    fail_304:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_305() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1152]
        test eax, eax
        jnz ready_305
        push 288
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_305
    ready_305:
        jmp eax
    fail_305:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_306() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1156]
        test eax, eax
        jnz ready_306
        push 289
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_306
    ready_306:
        jmp eax
    fail_306:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_307() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1160]
        test eax, eax
        jnz ready_307
        push 290
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_307
    ready_307:
        jmp eax
    fail_307:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_308() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1164]
        test eax, eax
        jnz ready_308
        push 291
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_308
    ready_308:
        jmp eax
    fail_308:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_262() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1168]
        test eax, eax
        jnz ready_262
        push 292
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_262
    ready_262:
        jmp eax
    fail_262:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_263() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1172]
        test eax, eax
        jnz ready_263
        push 293
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_263
    ready_263:
        jmp eax
    fail_263:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_264() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1176]
        test eax, eax
        jnz ready_264
        push 294
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_264
    ready_264:
        jmp eax
    fail_264:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_265() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1180]
        test eax, eax
        jnz ready_265
        push 295
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_265
    ready_265:
        jmp eax
    fail_265:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_266() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1184]
        test eax, eax
        jnz ready_266
        push 296
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_266
    ready_266:
        jmp eax
    fail_266:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_267() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1188]
        test eax, eax
        jnz ready_267
        push 297
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_267
    ready_267:
        jmp eax
    fail_267:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_268() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1192]
        test eax, eax
        jnz ready_268
        push 298
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_268
    ready_268:
        jmp eax
    fail_268:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_269() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1196]
        test eax, eax
        jnz ready_269
        push 299
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_269
    ready_269:
        jmp eax
    fail_269:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_270() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1200]
        test eax, eax
        jnz ready_270
        push 300
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_270
    ready_270:
        jmp eax
    fail_270:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_271() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1204]
        test eax, eax
        jnz ready_271
        push 301
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_271
    ready_271:
        jmp eax
    fail_271:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_272() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1208]
        test eax, eax
        jnz ready_272
        push 302
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_272
    ready_272:
        jmp eax
    fail_272:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_273() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1212]
        test eax, eax
        jnz ready_273
        push 303
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_273
    ready_273:
        jmp eax
    fail_273:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_274() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1216]
        test eax, eax
        jnz ready_274
        push 304
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_274
    ready_274:
        jmp eax
    fail_274:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_275() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1220]
        test eax, eax
        jnz ready_275
        push 305
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_275
    ready_275:
        jmp eax
    fail_275:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_276() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1224]
        test eax, eax
        jnz ready_276
        push 306
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_276
    ready_276:
        jmp eax
    fail_276:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_277() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1228]
        test eax, eax
        jnz ready_277
        push 307
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_277
    ready_277:
        jmp eax
    fail_277:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_309() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1232]
        test eax, eax
        jnz ready_309
        push 308
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_309
    ready_309:
        jmp eax
    fail_309:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_310() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1236]
        test eax, eax
        jnz ready_310
        push 309
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_310
    ready_310:
        jmp eax
    fail_310:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_311() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1240]
        test eax, eax
        jnz ready_311
        push 310
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_311
    ready_311:
        jmp eax
    fail_311:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_312() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1244]
        test eax, eax
        jnz ready_312
        push 311
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_312
    ready_312:
        jmp eax
    fail_312:
        mov eax, 50
        ret
    }
}
__declspec(naked) void _gh_fwd_313() {
    __asm {
        mov eax, dword ptr [g_realIphlpapiFns + 1248]
        test eax, eax
        jnz ready_313
        push 312
        call ResolveIphlpapiSlot
        add esp, 4
        test eax, eax
        jz fail_313
    ready_313:
        jmp eax
    fail_313:
        mov eax, 50
        ret
    }
}
}
