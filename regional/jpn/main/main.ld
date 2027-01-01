/* Japanese PSX.EXE, all addresses in the loaded image. */
ENTRY(_start)
SECTIONS {
  .rodata 0x80012000 : SUBALIGN(4) {
    *(.before_table)
    *cd_service.o(.rodata)
    *(.after_table)
  }
  .text 0x800139C4 : SUBALIGN(4) {
    build/usa/src/shared/runtime_hook.c.o(.text)
    *(.asm_800139cc)
    build/reg-jmain/frame.o(.text)
    build/reg-jmain/bootmain.o(.text)
    build/reg-jmain/file_index.o(.text)
    build/reg-jmain/disc_queue.o(.text)
    build/reg-jmain/disc_sort.o(.text)
    *(.asm_80014c44)
    build/usa/src/shared/cd_api.c.o(.text)
    build/usa/src/shared/cd_control.c.o(.text)
    build/reg-jmain/cd_read.o(.text)
    build/usa/src/shared/cd_stream.c.o(.text)
    build/usa/src/shared/cd_pos.c.o(.text)
    build/reg-jmain/cd_service.o(.text)
    build/reg-jmain/cd_wait.o(.text)
    build/reg-jmain/cd_send.o(.text)
    build/usa/src/shared/cd_mix.c.o(.text)
    build/reg-jmain/cd_drive.o(.text)
    build/usa/src/shared/cd_check.c.o(.text)
    build/usa/src/shared/cd_begin.c.o(.text)
    build/usa/src/shared/cd_retry.c.o(.text)
    build/usa/src/shared/cd_sector_ready.c.o(.text)
    build/reg-jmain/cd_request.o(.text)
    build/reg-jmain/cd_dma.o(.text)
    build/usa/src/shared/cd_dma_state.c.o(.text)
    build/usa/src/shared/cd_events.c.o(.text)
    build/reg-jmain/cd_init.o(.text)
    *(.asm_800170a8)
    build/reg-jmain/cd_calls.o(.text)
    *(.asm_80017208)
    build/usa/src/shared/disc_search.c.o(.text)
    build/usa/src/shared/disc_name.c.o(.text)
    build/usa/src/shared/disc_path.c.o(.text)
    build/usa/src/shared/disc_directory.c.o(.text)
    build/usa/src/shared/disc_entries.c.o(.text)
    build/usa/src/shared/disc_sector.c.o(.text)
    *(.asm_80017c20)
    build/usa/src/shared/stream_ring.c.o(.text)
    build/usa/src/shared/stream_dma.c.o(.text)
    build/usa/src/shared/stream_mode.c.o(.text)
    build/usa/src/shared/stream_release.c.o(.text)
    build/usa/src/shared/stream_clear.c.o(.text)
    build/usa/src/shared/stream_get.c.o(.text)
    build/usa/src/shared/stream_range.c.o(.text)
    build/usa/src/shared/stream_ready.c.o(.text)
    build/usa/src/shared/stream_transfer.c.o(.text)
    build/usa/src/shared/stream_copy.c.o(.text)
    *(.asm_80018d2c)
    build/reg-jmain/callback.o(.text)
    build/reg-jmain/interrupt.o(.text)
    build/usa/src/shared/clear_interrupt.c.o(.text)
    *(.asm_80019260)
    build/usa/src/shared/dma_init.c.o(.text)
    build/usa/src/shared/dma_interrupt.c.o(.text)
    build/usa/src/shared/clear_dma.c.o(.text)
    build/usa/src/shared/vblank.c.o(.text)
    build/usa/src/shared/clear_vblank.c.o(.text)
    *(.asm_80019744)
    build/usa/src/shared/vsync.c.o(.text)
  }
  .data 0x80019938 : SUBALIGN(4) {
    *(.disc_data)
    *bootmain.o(.data)
    *disc_queue.o(.data)
  }
  .unknown 0x8001AD98 (NOLOAD) : SUBALIGN(4) { *disc_queue.o(.scommon COMMON) }
  .files 0x8001EF68 (NOLOAD) : SUBALIGN(4) { *disc_search.c.o(.bss) }
  .directories 0x8001F568 (NOLOAD) : SUBALIGN(4) { *disc_directory.c.o(.bss) }
  /DISCARD/ : { *(*) }
}
ASSERT(SIZEOF(.rodata) == 0x19C4, "incorrect read-only data size")
ASSERT(SIZEOF(.text) == 0x5F74, "incorrect text size")
ASSERT(SIZEOF(.data) == 0x145C, "incorrect initialized data size")

_start = 0x800139CC;
fileNotFoundFormat = 0x8001348C;
discErrorMessage = 0x800134A4;
readErrorMessage = 0x800134B4;
gCdUnknown = 0x800134C0;
gCdDataMessage = 0x800134C8;
gCdTimeoutFormat = 0x80013620;
gCdCommandError = 0x80013640;
gCdDataError = 0x80013658;
gUnhandledCdInterrupt = 0x80013670;
gCdCommandFormat = 0x800136A4;
gCdMissingParameter = 0x800136AC;
gDriveInitFormat = 0x800136BC;
gDiscOpenMessage = 0x800136E4;
gReadRetryFormat = 0x800136F0;
gCdInitError = 0x80013718;
gPathDepthError = 0x80013730;
gBadPathError = 0x8001374C;
gReadDirectoryError = 0x80013764;
gSearchNameFormat = 0x80013780;
gNameFoundFormat = 0x800137A0;
gNameMissingFormat = 0x800137AC;
gVolumeReadError = 0x800137BC;
gVolumeIdentifier = 0x800137E8;
gBadVolumeError = 0x800137F0;
gPathTableReadError = 0x80013820;
gPathTableHeader = 0x80013844;
gPathTableFormat = 0x80013864;
gPathTableTotal = 0x80013878;
gDirectoryReadError = 0x8001389C;
gDirectoryHeader = 0x800138BC;
gDirectoryDot = 0x800138D8;
gDirectoryParent = 0x800138DC;
gDirectoryFormat = 0x800138E0;
gDirectoryTotal = 0x800138FC;
gStreamBusyFormat = 0x8001391C;
gStreamDmaTimeoutFormat = 0x8001394C;
gDmaErrorFormat = 0x80013998;
gVSyncTimeoutMessage = 0x800139B4;
EnterCriticalSection = 0x80014C44;
Exec = 0x80014C64;
bootPrintf = 0x80014C74;
biosVSyncPrintf = 0x80014C74;
biosExit = 0x80014C84;
DeliverEvent = 0x800170A8;
biosFlushCache = 0x80017208;
biosStrcmp = 0x80017C20;
biosStrncmp = 0x80017C30;
ExitCriticalSection = 0x80018D2C;
biosHookEntryInterrupt = 0x80019260;
biosChangeClearCounter = 0x80019270;
biosReturnFromException = 0x80019280;
biosSetJump = 0x80019290;
ChangeClearPAD = 0x80019744;
gBootFiles = 0x80019938;
gCdUsesLocation = 0x8001A86C;
gCdDebug = 0x8001A8EC;
gCdStatus = 0x8001A8F0;
gDiscId = 0x8001A8F4;
gCdCommands = 0x8001A8F8;
gCdInterrupts = 0x8001A978;
gExpectsCompletion = 0x8001A998;
gClearsReady = 0x8001AA18;
gReturnsStatus = 0x8001AA98;
gParameterCounts = 0x8001AB18;
gCdDmaState = 0x8001AB7C;
gDriveIndex = 0x8001AB98;
gDrivePort1 = 0x8001AB9C;
gDrivePort2 = 0x8001ABA0;
gDrivePort3 = 0x8001ABA4;
gDriveSpu = 0x8001ABA8;
gDrivePosition = 0x8001ABAC;
gDriveCommand = 0x8001ABB0;
gDriveSync = 0x8001ABB4;
gDriveReady = 0x8001ABB8;
gCdRequest = 0x8001ABBC;
gDriveDiscId = 0x8001ABE4;
gCdDelay = 0x8001ABE8;
gCdCommonDelay = 0x8001ABEC;
gCdDmaPriority = 0x8001ABF0;
gCdDmaAddress = 0x8001ABF4;
gCdDmaBlock = 0x8001ABF8;
gCdDmaControl = 0x8001ABFC;
gCachedDiscId = 0x8001AC00;
gCdIndexPort = 0x8001AC04;
gStreamResponsePort = 0x8001AC08;
gCdRequestPort = 0x8001AC10;
gStreamCdDelay = 0x8001AC14;
gStreamCommonDelay = 0x8001AC18;
gStreamDmaPriority = 0x8001AC1C;
gStreamDmaInterrupt = 0x8001AC20;
gStreamMdecDma = 0x8001AC24;
gStreamCdDma = 0x8001AC34;
gStreamIrqStatus = 0x8001AC48;
gStreamIrqMask = 0x8001AC4C;
gStreamFrame = 0x8001AC50;
gStreamLimit = 0x8001AC54;
gStreamChannel = 0x8001AC58;
gStreamState = 0x8001AC5C;
gStreamChunk = 0x8001AC60;
gCallbackOps = 0x8001AC80;
gCallbackState = 0x8001AC84;
gInInterrupt = 0x8001AC86;
gInterruptStatus = 0x8001ACE8;
gInterruptMask = 0x8001ACEC;
gDmaState = 0x8001ACF0;
gDmaHandlers = 0x8001ACF4;
gDmaInterruptReg = 0x8001AD14;
gCounterMode = 0x8001AD1C;
gVBlankState = 0x8001AD20;
gVBlankHandler = 0x8001AD24;
gVBlankCount = 0x8001AD28;
gVSyncStatus = 0x8001AD60;
gVSyncTimer = 0x8001AD64;
gLastTimer = 0x8001AD68;
gLastVBlank = 0x8001AD6C;
_gp = 0x8001AD78;
gFileIndex = 0x8001ADA0;
gProgramStack = 0x8001EDA4;
gPrograms = 0x8001EDA8;
gDriveSyncResult = 0x8001EF50;
gDriveReadyResult = 0x8001EF58;
gDriveDeadline = 0x8001EF60;
gDrivePolls = 0x8001EF64;
gCachedDirectory = 0x80020B68;
gDirectoryBuffer = 0x80020B6C;
gStreamHeader = 0x8002136C;
gStreamMode = 0x80021370;
gStreamRetry = 0x80021374;
gStreamRetries = 0x80021378;
gStreamCount = 0x8002137C;
gStreamNextIndex = 0x80021380;
gStreamWriteIndex = 0x80021384;
gStreamReadIndex = 0x80021388;
gStreamEnabled = 0x8002138C;
gStreamStart = 0x80021390;
gStreamEnd = 0x80021394;
gStreamCallback = 0x80021398;
gStreamDone = 0x8002139C;
gInterruptStackTop = 0x80022350;
gStreamBusy = 0x800223A0;
gStreamPending = 0x800223A4;
gStreamPayload = 0x800223A8;
gStreamRing = 0x800223AC;
gCdDataCallback = 0x800223B0;
gCdSyncCallback = 0x800223B4;
gRequestIds = 0x800223B8;
gCdReadyCallback = 0x800223E0;
gDiscQueue = 0x800223E4;
gFrameCount = 0x80022434;
