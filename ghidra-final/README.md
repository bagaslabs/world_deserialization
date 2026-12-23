# GrowLauncher world deserialization notes

Decompiled from `GrowLauncher v7.0.43/lib/arm64-v8a/libgrowtopia.so` in Ghidra. These are Ghidra's decompiler outputs, so names and types such as `FUN_...`, `undefined4`, and inferred parameter meanings are not original source names.

## `FUN_013dcbbc` — world load entry

```c
void FUN_013dcbbc(long param_1,undefined2 *param_2,uint param_3,undefined4 param_4)

{
  int iVar1;
  ushort uVar2;
  long lVar3;
  int iVar4;
  ulong uVar5;
  long lVar6;
  long lVar7;
  long lVar8;
  byte local_68;
  char local_67 [16];
  undefined2 uStack_57;
  undefined1 uStack_55;
  undefined4 uStack_54;
  int local_4c;
  long local_48;
  
  lVar3 = tpidr_el0;
  local_48 = *(long *)(lVar3 + 0x28);
  *(undefined1 *)(param_1 + 0x11728) = 0;
  FUN_013db708();
  if (param_2 != (undefined2 *)0x0) {
    *(undefined2 *)(param_1 + 2) = *param_2;
  }
  if (0x1c < *(ushort *)(param_1 + 2)) {
    FUN_017e8c3c("World::LoadFromMem() m_version %d > LATEST_TILE_FORMAT_VERSION(%d) might be vital error. worldId: %d"
                 ,*(ushort *)(param_1 + 2),0x1c,param_4);
  }
  if (param_2 != (undefined2 *)0x0) {
    *(undefined4 *)(param_1 + 0x1a0) = *(undefined4 *)(param_2 + 1);
  }
  local_4c = 6;
  FUN_018894c4(param_1 + 0x188,param_2,&local_4c,0);
  if ((param_3 & 1) != 0) {
    lVar8 = param_1 + 0x189;
    if ((*(byte *)(param_1 + 0x188) & 1) != 0) {
      lVar8 = *(long *)(param_1 + 0x198);
    }
    FUN_017e8a24("World::Load: Version %d. f: %d, Name: %s",*(undefined2 *)(param_1 + 2),
                 *(undefined4 *)(param_1 + 0x1a0),lVar8);
    if (*(ushort *)(param_1 + 2) < 0x1c) {
      FUN_017e8a24("World::Load: DataPackSize: %d, offset: %d",0x38,local_4c);
    }
    if (((DAT_023a7078 & 1) == 0) && (iVar4 = __cxa_guard_acquire(&DAT_023a7078), iVar4 != 0)) {
                    /* try { // try from 013dcf80 to 013dcf8b has its CatchHandler @ 013dd004 */
      FUN_01900a8c(&DAT_023a7070);
      __cxa_atexit(&LAB_0128d9d0,&DAT_023a7070,&PTR_LOOP_021fb790);
      __cxa_guard_release(&DAT_023a7078);
    }
    local_68 = 0x14;
    builtin_strncpy(local_67,"last_world",0xb);
                    /* try { // try from 013dccd4 to 013dcce7 has its CatchHandler @ 013dd01c */
    FUN_01900b54(&DAT_023a7070,&local_68,param_1 + 0x188);
    if ((local_68 & 1) != 0) {
      operator.delete((void *)CONCAT44(uStack_54,
                                       CONCAT13(uStack_55,CONCAT21(uStack_57,local_67[0xf]))));
    }
    if (((DAT_023a7078 & 1) == 0) && (iVar4 = __cxa_guard_acquire(&DAT_023a7078), iVar4 != 0)) {
                    /* try { // try from 013dcfc8 to 013dcfd3 has its CatchHandler @ 013dd000 */
      FUN_01900a8c(&DAT_023a7070);
      __cxa_atexit(&LAB_0128d9d0,&DAT_023a7070,&PTR_LOOP_021fb790);
      __cxa_guard_release(&DAT_023a7078);
    }
    local_68 = 0x24;
    uStack_57 = 0x6e6f;
    builtin_strncpy(local_67,"last_world_versi",0x10);
    uStack_55 = 0;
                    /* try { // try from 013dcd28 to 013dcd37 has its CatchHandler @ 013dd018 */
    FUN_01900b74(&DAT_023a7070,&local_68,*(undefined2 *)(param_1 + 2));
    if ((local_68 & 1) != 0) {
      operator.delete((void *)CONCAT44(uStack_54,
                                       CONCAT13(uStack_55,CONCAT21(uStack_57,local_67[0xf]))));
    }
  }
  local_68 = 0;
  FUN_01411360(param_1 + 0x60,param_2,&local_4c,0,param_3 & 1,*(undefined2 *)(param_1 + 2),0,
               &local_68,0);
  FUN_0140d7f8(param_1 + 0xa0,*(undefined4 *)(param_1 + 0x68),*(undefined4 *)(param_1 + 0x6c));
  if ((param_3 & 1) != 0) {
    local_4c = local_4c + 0xc;
  }
  iVar4 = FUN_014160ac(param_1 + 0x60);
  if (iVar4 == 0) {
    lVar8 = param_1 + 0x189;
    if ((*(byte *)(param_1 + 0x188) & 1) != 0) {
      lVar8 = *(long *)(param_1 + 0x198);
    }
    FUN_017e8c3c("Map %s failed load due to corruption",lVar8);
    goto LAB_013dcf40;
  }
  uVar5 = FUN_0140e4dc(param_1 + 0xa0,param_2,&local_4c,0,param_3 & 1);
  if ((uVar5 & 1) == 0) {
    lVar8 = param_1 + 0x189;
    if ((*(byte *)(param_1 + 0x188) & 1) != 0) {
      lVar8 = *(long *)(param_1 + 0x198);
    }
    FUN_017e8de4("PERFNOTE: World name for object error is %s ",lVar8);
  }
  uVar2 = *(ushort *)(param_1 + 2);
  if (uVar2 < 3) {
LAB_013dcee0:
    if ((param_3 & 1) != 0) {
      FUN_017e8a24("World::Load: On end: offset: %d",local_4c);
    }
  }
  else {
    if (param_2 == (undefined2 *)0x0) {
      if ((uVar2 < 0x1b) || ((param_3 & 1) == 0)) {
        local_4c = local_4c + 0xc;
      }
      else {
        local_4c = local_4c + 0x10;
      }
      if (uVar2 < 0x1c) goto LAB_013dcee0;
      local_4c = local_4c + 2;
    }
    else {
      *(undefined2 *)(param_1 + 0x1a8) = *(undefined2 *)((long)param_2 + (long)local_4c);
      *(undefined2 *)(param_1 + 0x1b0) = *(undefined2 *)((long)param_2 + (long)(local_4c + 2));
      *(undefined2 *)(param_1 + 0x1b2) = *(undefined2 *)((long)param_2 + (long)(local_4c + 4));
      *(undefined2 *)(param_1 + 0x1b4) = *(undefined2 *)((long)param_2 + (long)(local_4c + 6));
      *(undefined4 *)(param_1 + 0x1b8) = *(undefined4 *)((long)param_2 + (long)(local_4c + 8));
      iVar1 = local_4c + 0xc;
      if ((0x1a < uVar2) && ((param_3 & 1) != 0)) {
        *(undefined4 *)(param_1 + 0x1a4) = *(undefined4 *)((long)param_2 + (long)iVar1);
        iVar1 = local_4c + 0x10;
      }
      local_4c = iVar1;
      if (uVar2 < 0x1c) goto LAB_013dcee0;
      *(undefined2 *)(param_1 + 0x1aa) = *(undefined2 *)((long)param_2 + (long)local_4c);
      local_4c = local_4c + 2;
      *(undefined4 *)(param_1 + 0x1ac) = *(undefined4 *)((long)param_2 + (long)local_4c);
    }
    local_4c = local_4c + 4;
  }
  FUN_01410e20(param_1 + 0x60);
  if (*(long *)(param_1 + 0x330) != 0) {
    for (lVar8 = *(long *)(param_1 + 0x328); lVar8 != param_1 + 800; lVar8 = *(long *)(lVar8 + 8)) {
      lVar6 = *(long *)(lVar8 + 0x10);
      lVar7 = *(long *)(lVar6 + 0x78);
      if (lVar7 != 0) {
        *(undefined4 *)(lVar7 + 100) = 0;
      }
      FUN_013c07c4(lVar6,0x40);
    }
  }
  *(undefined1 *)(param_1 + 0x11728) = 1;
LAB_013dcf40:
  if (*(long *)(lVar3 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar4 != 0);
  }
  return;
}

```

## `FUN_01411360` — `WorldTileMap` processing

```c
void FUN_01411360(long param_1,long param_2,int *param_3,uint param_4,uint param_5,uint param_6,
                 int param_7,undefined1 *param_8)

{
  bool bVar1;
  short sVar2;
  long extraout_x1;
  int iVar3;
  ulong uVar4;
  int iVar5;
  int iVar6;
  long lVar7;
  ulong uVar8;
  long lVar9;
  uint uVar10;
  uint uVar11;
  long lVar12;
  long *plVar13;
  undefined8 uVar14;
  
  *param_8 = 0;
  if (param_2 == 0) {
    *param_3 = *param_3 + 4;
  }
  else if ((param_4 & 1) == 0) {
    *(undefined4 *)(param_1 + 8) = *(undefined4 *)(param_2 + *param_3);
    iVar3 = *param_3;
    *param_3 = iVar3 + 4;
    *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(param_2 + (iVar3 + 4));
  }
  else {
    *(undefined4 *)(param_2 + *param_3) = *(undefined4 *)(param_1 + 8);
    iVar3 = *param_3;
    *param_3 = iVar3 + 4;
    *(undefined4 *)(param_2 + (iVar3 + 4)) = *(undefined4 *)(param_1 + 0xc);
  }
  plVar13 = (long *)(param_1 + 0x18);
  iVar6 = *param_3;
  uVar10 = (int)((ulong)(*(long *)(param_1 + 0x20) - *plVar13) >> 4) * -0x11111111;
  uVar4 = (ulong)uVar10;
  iVar3 = iVar6 + 4;
  *param_3 = iVar3;
  if (param_2 != 0) {
    if ((param_4 & 1) != 0) {
      *(uint *)(param_2 + iVar3) = uVar10;
      *param_3 = *param_3 + 4;
      goto LAB_0141148c;
    }
    uVar4 = (ulong)*(uint *)(param_2 + iVar3);
  }
  *param_3 = iVar6 + 8;
  if ((((param_6 & 0xffff) < 0x1c) && ((param_4 & 1) == 0)) && ((param_5 & 1) != 0)) {
    FUN_017e8a24("WorldTileMap: size: %d, %d; count: %d",*(undefined4 *)(param_1 + 8),
                 *(undefined4 *)(param_1 + 0xc));
  }
LAB_0141148c:
  iVar3 = (int)uVar4;
  if (iVar3 < 0xfe02) {
    lVar9 = *(long *)(param_1 + 0x20);
    lVar7 = lVar9 - *(long *)(param_1 + 0x18) >> 4;
    uVar8 = (ulong)iVar3;
    bVar1 = uVar8 < (ulong)(lVar7 * -0x1111111111111111);
    lVar7 = uVar8 + lVar7 * 0x1111111111111111;
    if (bVar1 || lVar7 == 0) {
      if (bVar1) {
        lVar12 = *(long *)(param_1 + 0x18) + (long)iVar3 * 0xf0;
        while (lVar9 != lVar12) {
          lVar9 = lVar9 + -0xf0;
          FUN_013bf220(lVar9,lVar7);
          lVar7 = extraout_x1;
        }
        *(long *)(param_1 + 0x20) = lVar12;
      }
    }
    else {
      FUN_0141771c(plVar13);
    }
    iVar6 = *(int *)(param_1 + 8);
    if ((0 < iVar6) && (iVar5 = *(int *)(param_1 + 0xc), 0 < iVar5)) {
      uVar10 = 0;
      do {
        if (0 < iVar5) {
          uVar11 = 0;
          do {
            lVar9 = *(long *)(param_1 + 0x18) +
                    (long)(int)(uVar10 + *(int *)(param_1 + 8) * uVar11) * 0xf0;
            if (*(int *)(param_1 + 8) <= (int)uVar10) {
              lVar9 = 0;
            }
            FUN_013c1dd4(lVar9,uVar10,uVar11,param_1);
            lVar9 = *(long *)(param_1 + 0x18) +
                    (long)(int)((uVar10 & 0xffff) + *(int *)(param_1 + 8) * (uVar11 & 0xffff)) *
                    0xf0;
            if (*(int *)(param_1 + 0xc) <= (int)(uVar11 & 0xffff) ||
                *(int *)(param_1 + 8) <= (int)(uVar10 & 0xffff)) {
              lVar9 = 0;
            }
            FUN_01412eac(param_1,lVar9);
            iVar5 = *(int *)(param_1 + 0xc);
            uVar11 = uVar11 + 1;
          } while ((int)uVar11 < iVar5);
          iVar6 = *(int *)(param_1 + 8);
        }
        uVar10 = uVar10 + 1;
      } while ((int)uVar10 < iVar6);
    }
    if ((param_5 & 1) != 0) {
      iVar6 = *param_3;
      if (param_2 == 0) {
        iVar6 = iVar6 + 4;
      }
      else if ((param_4 & 1) == 0) {
        iVar6 = iVar6 + 4;
        *param_3 = iVar6;
      }
      else {
        *(undefined4 *)(param_2 + iVar6) = 0;
        iVar6 = *param_3;
        *param_3 = iVar6 + 4;
        *(undefined1 *)(param_2 + (iVar6 + 4)) = 0;
        iVar6 = *param_3;
      }
      *param_3 = iVar6 + 1;
    }
    *(undefined2 *)(param_1 + 0x10) = 0;
    if (0 < iVar3) {
      uVar14 = NEON_fmov(0x3f800000,4);
      lVar9 = 0;
      do {
        if ((param_7 != 0) && ((int)((float)param_7 * 0.9) < *param_3)) {
          FUN_017e8de4(
                      "WorldTileMap::Serialize() [fatal failed in serailziation] offset %d has reach risk level, abort serailization"
                      );
          goto LAB_014118bc;
        }
        sVar2 = FUN_013c2590(*plVar13 + lVar9);
        if (((sVar2 == 0x654) && ((param_4 & 1) == 0)) && ((param_5 & 1) == 0)) {
          FUN_013bf478(*plVar13 + lVar9,0x652);
          FUN_013c117c(*(long *)(param_1 + 0x18) + lVar9,param_2,param_3,0,
                       *(undefined8 *)(param_1 + 0x30),0,param_6);
          FUN_013bf478(*(long *)(param_1 + 0x18) + lVar9,0x654);
        }
        else {
          sVar2 = FUN_013c2590(*plVar13 + lVar9);
          if (((sVar2 == 0x658) && ((param_4 & 1) == 0)) && ((param_5 & 1) == 0)) {
            FUN_013bf478(*plVar13 + lVar9,0x656);
            FUN_013c117c(*(long *)(param_1 + 0x18) + lVar9,param_2,param_3,0,
                         *(undefined8 *)(param_1 + 0x30),0,param_6);
            FUN_013bf478(*(long *)(param_1 + 0x18) + lVar9,0x658);
          }
          else {
            sVar2 = FUN_013c2590(*plVar13 + lVar9);
            if (((sVar2 == 0x176a) && ((param_4 & 1) == 0)) && ((param_5 & 1) == 0)) {
              FUN_013bf478(*plVar13 + lVar9,0x1768);
              FUN_013c117c(*(long *)(param_1 + 0x18) + lVar9,param_2,param_3,0,
                           *(undefined8 *)(param_1 + 0x30),0,param_6);
              FUN_013bf478(*(long *)(param_1 + 0x18) + lVar9,0x176a);
            }
            else {
              sVar2 = FUN_013c2590(*plVar13 + lVar9);
              if ((sVar2 == 0x95e) && ((param_5 & 1) == 0)) {
                FUN_013bf478(*plVar13 + lVar9,0);
              }
              if (((param_5 & 1) == 0) &&
                 (((sVar2 = FUN_013c2590(*plVar13 + lVar9), sVar2 == 0x10c8 ||
                   (sVar2 = FUN_013c2590(*plVar13 + lVar9), sVar2 == 0x114e)) ||
                  (sVar2 = FUN_013c2590(*plVar13 + lVar9), sVar2 == 0x1150)))) {
                FUN_013c07c4(*plVar13 + lVar9,0x40);
              }
              FUN_013c117c(*(long *)(param_1 + 0x18) + lVar9,param_2,param_3,param_4 & 1,
                           *(undefined8 *)(param_1 + 0x30),param_5 & 1,param_6);
            }
          }
        }
        if (((param_4 & 1) == 0) &&
           (uVar8 = FUN_013a34e4(*(undefined2 *)(*plVar13 + lVar9 + 0x50)), (uVar8 & 1) != 0)) {
          *(undefined8 *)(*plVar13 + lVar9 + 0xa4) = uVar14;
        }
        lVar7 = FUN_013c20f0(*plVar13 + lVar9);
        if ((*(int *)(lVar7 + 4) == 3) && ((param_4 & 1) == 0)) {
          FUN_013c07c4(*plVar13 + lVar9,0xe000);
        }
        if ((*(ushort *)(*plVar13 + lVar9 + 0x52) >> 0xc & 1) != 0) {
          *(short *)(param_1 + 0x10) = *(short *)(param_1 + 0x10) + 1;
        }
        lVar9 = lVar9 + 0xf0;
      } while (uVar4 * 0xf0 != lVar9);
    }
  }
  else {
    FUN_017e8de4("Map wants to load %d tiles?  <vader> NOOOOoooo",uVar4);
LAB_014118bc:
    *param_8 = 1;
  }
  return;
}

```

## Current observations

- `FUN_013dcbbc` initializes the byte cursor to offset `6`, reads the world name through `FUN_018894c4`, then calls `FUN_01411360` with the same buffer and cursor.
- `FUN_01411360` handles width, height, and tile count, then iterates map tiles. Each in-memory tile occupies `0xF0` bytes in the vector; this is not the serialized packet size of a tile.
- `FUN_013c117c` is called for individual tile records and is the next function to inspect for foreground/background, flags, and extra-data parsing.
- The map parser also contains version- and tile-ID-specific handling. Preserve those branches when reconstructing the format.
## `FUN_013c117c` — per-tile serialization / deserialization

```c
void FUN_013c117c(long param_1,long param_2,int *param_3,uint param_4,long param_5,uint param_6,
                 ushort param_7)

{
  undefined2 *puVar1;
  int iVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  undefined2 *puVar6;
  short sVar7;
  undefined4 uVar8;
  long lVar9;
  void *pvVar10;
  ushort *local_68;
  
  sVar3 = *(short *)(param_1 + 4);
  uVar4 = *(ushort *)(param_1 + 0x52);
  if (param_2 == 0) {
    iVar2 = *param_3;
    *param_3 = iVar2 + 6;
    uVar5 = *(ushort *)(param_1 + 0x52);
    *param_3 = iVar2 + 8;
  }
  else if ((param_4 & 1) == 0) {
    *(undefined2 *)(param_1 + 4) = *(undefined2 *)(param_2 + *param_3);
    iVar2 = *param_3;
    *param_3 = iVar2 + 2;
    *(undefined2 *)(param_1 + 0x50) = *(undefined2 *)(param_2 + (iVar2 + 2));
    iVar2 = *param_3;
    *param_3 = iVar2 + 2;
    *(undefined2 *)(param_1 + 0xc0) = *(undefined2 *)(param_2 + (iVar2 + 2));
    iVar2 = *param_3;
    *param_3 = iVar2 + 2;
    *(undefined2 *)(param_1 + 0x52) = *(undefined2 *)(param_2 + (iVar2 + 2));
    uVar5 = *(ushort *)(param_1 + 0x52);
    *param_3 = *param_3 + 2;
  }
  else {
    *(undefined2 *)(param_2 + *param_3) = *(undefined2 *)(param_1 + 4);
    iVar2 = *param_3;
    *param_3 = iVar2 + 2;
    *(undefined2 *)(param_2 + (iVar2 + 2)) = *(undefined2 *)(param_1 + 0x50);
    iVar2 = *param_3;
    *param_3 = iVar2 + 2;
    *(undefined2 *)(param_2 + (iVar2 + 2)) = *(undefined2 *)(param_1 + 0xc0);
    iVar2 = *param_3;
    *param_3 = iVar2 + 2;
    *(undefined2 *)(param_2 + (iVar2 + 2)) = *(undefined2 *)(param_1 + 0x52);
    uVar5 = *(ushort *)(param_1 + 0x52);
    *param_3 = *param_3 + 2;
  }
  if ((uVar5 >> 2 & 1) != 0) {
    lVar9 = FUN_012cda70();
    FUN_01354ee8(lVar9 + 0x550,*(undefined2 *)(param_1 + 4),1);
  }
  local_68 = (ushort *)(param_1 + 0x50);
  if ((param_4 & 1) == 0) {
    uVar5 = *(ushort *)(param_1 + 4);
    lVar9 = FUN_0139a6e4();
    if ((int)((ulong)(*(long *)(lVar9 + 0x10) - *(long *)(lVar9 + 8)) >> 3) * 0x1fdcd759 <=
        (int)(uint)uVar5) {
      lVar9 = param_5 + 0x189;
      if ((*(byte *)(param_5 + 0x188) & 1) != 0) {
        lVar9 = *(long *)(param_5 + 0x198);
      }
      FUN_017e8a24("Illegal item %d in %s",*(undefined2 *)(param_1 + 4),lVar9);
      FUN_013bf478(param_1,0);
    }
    uVar5 = *local_68;
    lVar9 = FUN_0139a6e4();
    if ((int)((ulong)(*(long *)(lVar9 + 0x10) - *(long *)(lVar9 + 8)) >> 3) * 0x1fdcd759 <=
        (int)(uint)uVar5) {
      lVar9 = param_5 + 0x189;
      if ((*(byte *)(param_5 + 0x188) & 1) != 0) {
        lVar9 = *(long *)(param_5 + 0x198);
      }
      FUN_017e8a24("Illegal item %d in %s",*local_68,lVar9);
      *local_68 = 0;
    }
  }
  if ((*(ushort *)(param_1 + 0x52) >> 1 & 1) != 0) {
    if (param_2 != 0) {
      puVar1 = (undefined2 *)(param_2 + *param_3);
      puVar6 = (undefined2 *)(param_1 + 0xc0);
      if ((param_4 & 1) == 0) {
        puVar1 = (undefined2 *)(param_1 + 0xc0);
        puVar6 = (undefined2 *)(param_2 + *param_3);
      }
      *puVar1 = *puVar6;
    }
    *param_3 = *param_3 + 2;
  }
  if ((((param_7 == 0) && ((param_6 & 1) == 0)) && ((param_4 & 1) == 0)) &&
     (*(short *)(param_1 + 4) == 0x1c8)) {
    FUN_017e8a24("Found dice, removing");
    if (param_5 != 0) {
      FUN_013bf5a8(param_1,0,0,param_5,1);
      return;
    }
  }
  else {
    if ((param_5 != 0) && ((param_4 & 1) == 0)) {
      FUN_013bf5a8(param_1,*(short *)(param_1 + 4),*(undefined2 *)(param_1 + 0x58),param_5,1);
    }
    if ((*(ushort *)(param_1 + 0x52) & 1) != 0) {
      pvVar10 = *(void **)(param_1 + 0x78);
      if (pvVar10 == (void *)0x0) {
        pvVar10 = operator.new(0x140);
                    /* try { // try from 013c1434 to 013c143b has its CatchHandler @ 013c160c */
        FUN_013d5168();
        *(void **)(param_1 + 0x78) = pvVar10;
      }
      FUN_013d5884(pvVar10,param_2,param_3,param_4 & 1,param_5,param_6 & 1,param_1,param_7);
      if (((char)(*(long **)(param_1 + 0x78))[1] == '\0') && ((param_4 & 1) == 0)) {
        (**(code **)(**(long **)(param_1 + 0x78) + 8))();
        *(undefined8 *)(param_1 + 0x78) = 0;
        sVar7 = DAT_02394210;
        uVar5 = *(ushort *)(param_1 + 0x52) & 0xfffe;
        *(ushort *)(param_1 + 0x52) = uVar5;
        *(ushort *)(param_1 + 0xae) = *(short *)(param_1 + 4) + uVar5 + sVar7;
      }
    }
    if (((sVar3 == 0x17c4) && (param_5 != 0)) && (*(short *)(param_1 + 4) != 0x17c4)) {
      FUN_013e025c(param_5,param_1);
    }
    if (((((uVar4 ^ *(ushort *)(param_1 + 0x52)) >> 6 & 1) != 0) || (*(int *)(param_1 + 0xd4) == 0))
       && ((sVar3 = *(short *)(param_1 + 4), sVar3 == 0x180a ||
           ((sVar3 == 0x2150 || (sVar3 == 0x1c22)))))) {
      FUN_0112a560();
      FUN_0152f430();
      uVar8 = FUN_01530498();
      *(undefined4 *)(param_1 + 0xd4) = uVar8;
    }
    if (0x14 < param_7) {
      if ((param_4 & 1) == 0) {
        FUN_013c17ac(param_1,param_2,param_3,param_5,param_1,param_6 & 1);
        return;
      }
      FUN_013c1650();
      return;
    }
  }
  return;
}

```

## Findings from `FUN_013c117c`

- `param_3` is advanced as the byte cursor. `param_4 & 1` selects read/write direction: the read branch copies fields from `param_2` into the in-memory tile; the write branch copies them back into the buffer.
- The tile flags are read into the field at `param_1 + 0x52`. Bit `0x0001` allocates/dispatches extra data through `FUN_013d5884`; bit `0x0002` consumes a further 16-bit parent value.
- `param_7` is passed as the map version. For versions greater than `0x14`, the function calls `FUN_013c17ac`; older versions take the `FUN_013c1650` path.
- In the read branch, the decompiler shows reads at cursor offsets `0`, `+4`, `+6`, and `+8`, while advancing the cursor by 8 bytes total. This appears inconsistent with an 8-byte four-`u16` tile header and needs verification in the Listing/assembly before treating the pseudocode offsets as the packet layout.
- The next useful function for decoding each extra type is `FUN_013d5884`.
## `FUN_013d5884` — `TileExtra` dispatcher

```c
void FUN_013d5884(long param_1,long param_2,int *param_3,uint param_4,long param_5,uint param_6,
                 ulong param_7,int param_8)

{
  undefined4 *puVar1;
  uint *puVar2;
  undefined1 *puVar3;
  void *pvVar4;
  byte bVar5;
  long lVar6;
  undefined1 *puVar7;
  bool bVar8;
  short sVar9;
  undefined2 uVar10;
  undefined4 uVar11;
  int iVar12;
  undefined4 *puVar13;
  byte *pbVar14;
  undefined8 uVar15;
  int *piVar16;
  ulong extraout_x1;
  ulong extraout_x1_00;
  ulong extraout_x1_01;
  ulong extraout_x1_02;
  ulong extraout_x1_03;
  ulong extraout_x1_04;
  ulong extraout_x1_05;
  ulong extraout_x1_06;
  undefined1 uVar17;
  ushort uVar18;
  undefined4 uVar19;
  undefined8 *puVar20;
  uint *puVar21;
  ulong uVar22;
  ulong uVar23;
  uint *puVar24;
  uint extraout_w10;
  uint extraout_w10_00;
  uint extraout_w10_01;
  uint extraout_w10_02;
  uint extraout_w10_03;
  uint extraout_w10_04;
  uint extraout_w10_05;
  uint extraout_w10_06;
  uint extraout_w10_07;
  long lVar25;
  uint *puVar26;
  uint extraout_w11;
  uint extraout_w11_00;
  uint extraout_w11_01;
  ulong uVar27;
  ulong uVar28;
  uint *puVar29;
  uint *puVar30;
  ulong uVar31;
  uint uVar32;
  long lVar33;
  long *plVar34;
  uint *puVar35;
  uint uVar36;
  uint *puVar37;
  int iVar38;
  int iVar39;
  int iVar40;
  int iVar41;
  int iVar42;
  int iVar44;
  undefined8 uVar43;
  int iVar45;
  int iVar47;
  undefined8 uVar46;
  undefined8 uVar48;
  undefined8 uVar49;
  undefined8 uVar50;
  undefined8 uVar51;
  undefined4 unaff_s8;
  undefined4 unaff_s9;
  undefined4 unaff_s10;
  undefined4 unaff_s11;
  undefined4 unaff_s12;
  undefined4 unaff_s13;
  undefined4 unaff_s14;
  undefined4 unaff_s15;
  int local_194;
  undefined4 uStack_190;
  undefined4 local_18c;
  int local_188;
  undefined4 local_184;
  undefined4 local_180;
  undefined4 local_17c;
  undefined4 local_178;
  int local_174;
  undefined4 uStack_170;
  int local_16c;
  undefined4 uStack_168;
  undefined4 local_164;
  int local_160;
  int local_15c;
  undefined4 uStack_158;
  undefined4 local_154;
  int local_11c;
  ulong local_108;
  ulong uStack_100;
  void *local_f8;
  ulong local_f0;
  undefined8 uStack_e8;
  void *local_e0;
  undefined8 local_d0;
  undefined8 uStack_c8;
  void *local_c0;
  long local_b0;
  undefined1 auStack_a8 [8];
  
  lVar6 = tpidr_el0;
  local_b0 = *(long *)(lVar6 + 0x28);
  FUN_013d8328(param_1,0);
  uVar32 = param_4 & param_6;
  if (((uVar32 & 1) != 0) && (uVar36 = *(byte *)(param_1 + 8) - 6, uVar36 < 0x3b)) {
    if ((1L << ((ulong)uVar36 & 0x3f) & 0xc3U) != 0) {
      if (param_2 == 0) {
        *param_3 = *param_3 + 1;
        FUN_018894c4(param_1 + 0x28,0,param_3,1);
      }
      else {
        *(undefined1 *)(param_2 + *param_3) = 2;
        *param_3 = *param_3 + 1;
        FUN_018894c4(param_1 + 0x28,param_2,param_3,1);
        *(undefined4 *)(param_2 + *param_3) = *(undefined4 *)(param_1 + 0xc);
      }
      *param_3 = *param_3 + 4;
      *(undefined4 *)(param_1 + 0x58) = 0;
      goto LAB_013d7ea0;
    }
    if ((ulong)uVar36 != 0x3a) goto LAB_013d59cc;
    if (param_2 == 0) {
      *param_3 = *param_3 + 1;
      FUN_018894c4(param_1 + 0x28,0,param_3,1);
    }
    else {
      *(undefined1 *)(param_2 + *param_3) = 0x38;
      *param_3 = *param_3 + 1;
      FUN_018894c4(param_1 + 0x28,param_2,param_3,1);
      *(undefined4 *)(param_2 + *param_3) = *(undefined4 *)(param_1 + 100);
    }
    goto LAB_013d7e94;
  }
LAB_013d59cc:
  if (param_2 != 0) {
    if ((param_4 & 1) == 0) {
      *(undefined1 *)(param_1 + 8) = *(undefined1 *)(param_2 + *param_3);
    }
    else {
      *(undefined1 *)(param_2 + *param_3) = *(undefined1 *)(param_1 + 8);
    }
  }
  *param_3 = *param_3 + 1;
  bVar5 = *(byte *)(param_1 + 8);
  if (0x52 < bVar5) {
    local_d0 = 0;
    uStack_c8 = 0;
    local_c0 = (void *)0x0;
    if (param_5 == 0) {
      uVar22 = 0;
    }
    else {
                    /* try { // try from 013d5a18 to 013d5a53 has its CatchHandler @ 013d82f8 */
      std::__ndk1::basic_string<>::operator=
                ((basic_string<> *)&local_d0,(basic_string *)(param_5 + 0x188));
      bVar5 = *(byte *)(param_1 + 8);
      uVar22 = local_d0 & 0xff;
    }
    pvVar4 = local_c0;
    if ((uVar22 & 1) == 0) {
      pvVar4 = (void *)((long)&local_d0 + 1);
    }
    FUN_017e8a24("Bad type of %d detected in tileextra. WorldName: %s",bVar5,pvVar4);
    if ((local_d0 & 1) != 0) {
      operator.delete(local_c0);
    }
    bVar5 = *(byte *)(param_1 + 8);
  }
  switch(bVar5) {
  case 1:
    if ((param_6 & 1) == 0) {
      if (param_7 != 0) {
        FUN_013c20f0();
        uVar22 = FUN_013a4244();
        if ((uVar22 & 1) != 0) {
          std::__ndk1::basic_string<>::assign((char *)(param_1 + 0x28));
          std::__ndk1::basic_string<>::assign((char *)(param_1 + 0x10));
          std::__ndk1::basic_string<>::assign((char *)(param_1 + 0x40));
        }
      }
      FUN_018894c4(param_1 + 0x10,param_2,param_3,param_4 & 1);
      FUN_018894c4(param_1 + 0x28,param_2,param_3,param_4 & 1);
      pbVar14 = (byte *)(param_1 + 0x40);
LAB_013d7180:
      uVar32 = param_4 & 1;
    }
    else if ((param_4 & 1) == 0) {
      pbVar14 = (byte *)(param_1 + 0x28);
      uVar32 = 0;
    }
    else {
      if ((param_7 == 0) ||
         (((sVar9 = FUN_013c2590(param_7), sVar9 != 0x692 &&
           (sVar9 = FUN_013c2590(param_7), sVar9 != 0x126e)) &&
          (sVar9 = FUN_013c2590(param_7), sVar9 != 0x2b80)))) {
        pbVar14 = (byte *)(param_1 + 0x10);
        uVar22 = (ulong)(*pbVar14 >> 1);
        if ((*pbVar14 & 1) != 0) {
          uVar22 = *(ulong *)(param_1 + 0x18);
        }
        if (uVar22 == 0) {
          if ((*(byte *)(param_1 + 0x28) & 1) == 0) {
            uStack_c8 = *(ulong *)(param_1 + 0x30);
            local_d0 = *(ulong *)(param_1 + 0x28);
            local_c0 = *(void **)(param_1 + 0x38);
          }
          else {
            FUN_00dd19a0(&local_d0,*(undefined8 *)(param_1 + 0x38),*(undefined8 *)(param_1 + 0x30));
          }
          uVar22 = std::__ndk1::basic_string<>::find((char)auStack_a8 + -0x28,0x3a);
          if (uVar22 != 0xffffffffffffffff) {
                    /* try { // try from 013d8258 to 013d8283 has its CatchHandler @ 013d82cc */
            std::__ndk1::basic_string<>::erase((ulong)&local_d0,uVar22);
            std::__ndk1::basic_string<>::append((char *)&local_d0);
          }
          FUN_018894c4(&local_d0,param_2,param_3,1);
          if ((local_d0 & 1) != 0) {
            operator.delete(local_c0);
          }
          goto switchD_013d5a8c_caseD_42;
        }
      }
      else {
        pbVar14 = (byte *)(param_1 + 0x28);
      }
      uVar32 = 1;
    }
    FUN_018894c4(pbVar14,param_2,param_3,uVar32);
  case 0x42:
switchD_013d5a8c_caseD_42:
    lVar25 = param_1 + 9;
LAB_013d7c94:
    FUN_013d863c(lVar25,param_2,param_3,param_4 & 1);
    break;
  case 2:
    if ((param_7 == 0) || (uVar22 = FUN_013c1e38(), (uVar22 & 1) == 0)) {
      if ((uVar32 & 1) != 0) {
        if ((*(byte *)(param_1 + 0x28) & 1) == 0) {
          uStack_e8 = *(undefined8 *)(param_1 + 0x30);
          local_f0 = *(ulong *)(param_1 + 0x28);
          local_e0 = *(void **)(param_1 + 0x38);
        }
        else {
          FUN_00dd19a0(&local_f0,*(undefined8 *)(param_1 + 0x38),*(undefined8 *)(param_1 + 0x30));
        }
                    /* try { // try from 013d7b20 to 013d7b33 has its CatchHandler @ 013d82dc */
        FUN_013b3124(&local_d0,&local_f0,1,0);
        if ((local_f0 & 1) != 0) {
          operator.delete(local_e0);
        }
                    /* try { // try from 013d7b4c to 013d7b5f has its CatchHandler @ 013d82d4 */
        FUN_018894c4(&local_d0,param_2,param_3,1);
        goto LAB_013d7b60;
      }
      lVar25 = param_1 + 0x28;
LAB_013d7b7c:
      FUN_018894c4(lVar25,param_2,param_3,param_4 & 1);
    }
    else {
      if ((uVar32 & 1) == 0) {
        lVar25 = param_1 + 0x40;
        goto LAB_013d7b7c;
      }
      local_d0 = 0;
      uStack_c8 = 0;
      local_c0 = (void *)0x0;
                    /* try { // try from 013d5f04 to 013d5f17 has its CatchHandler @ 013d82d0 */
      FUN_018894c4(&local_d0,param_2,param_3,1);
LAB_013d7b60:
      if ((local_d0 & 1) != 0) {
        operator.delete(local_c0);
        puVar13 = (undefined4 *)(param_1 + 0xc);
        goto LAB_013d5a98;
      }
    }
    puVar13 = (undefined4 *)(param_1 + 0xc);
    goto LAB_013d5a98;
  case 3:
    FUN_013d863c(param_1 + 9,param_2,param_3,param_4 & 1);
    FUN_013d866c(param_1 + 0xc,param_2,param_3,param_4 & 1);
    plVar34 = (long *)(param_1 + 0x80);
    local_d0 = CONCAT44(local_d0._4_4_,(int)((ulong)(*(long *)(param_1 + 0x88) - *plVar34) >> 2));
    FUN_013d866c(&local_d0,param_2,param_3,param_4 & 1);
    if ((param_4 & 1) == 0) {
      FUN_013d86a8(plVar34,(long)(int)local_d0);
    }
    if (0 < (int)local_d0) {
      FUN_01889714(*plVar34,param_2,(int)local_d0 << 2,param_3,param_4 & 1);
    }
    if ((0xb < *(ushort *)(param_5 + 2)) &&
       (FUN_013d866c(param_1 + 0x138,param_2,param_3,param_4 & 1), 0xc < *(ushort *)(param_5 + 2)))
    {
      puVar13 = (undefined4 *)(param_1 + 0x13c);
      goto LAB_013d5a98;
    }
    break;
  case 4:
    goto switchD_013d5a8c_caseD_4;
  case 6:
  case 7:
  case 0xc:
  case 0xd:
    FUN_018894c4(param_1 + 0x10,param_2,param_3,param_4 & 1);
    FUN_018894c4(param_1 + 0x28,param_2,param_3,param_4 & 1);
    FUN_018894c4(param_1 + 0x40,param_2,param_3,param_4 & 1);
    if (param_2 != 0) {
      puVar3 = (undefined1 *)(param_2 + *param_3);
      puVar7 = (undefined1 *)(param_1 + 9);
      if ((param_4 & 1) == 0) {
        puVar3 = (undefined1 *)(param_1 + 9);
        puVar7 = (undefined1 *)(param_2 + *param_3);
      }
      *puVar3 = *puVar7;
    }
    *param_3 = *param_3 + 1;
    *(undefined4 *)(param_1 + 0x58) = 0;
    break;
  case 8:
  case 0x10:
    goto switchD_013d5a8c_caseD_8;
  case 9:
    FUN_013d86d4(param_1 + 0x5c,param_2,param_3,param_4 & 1);
    if (param_7 == 0) goto LAB_013d7ea0;
    sVar9 = FUN_013c2590(param_7);
    if ((sVar9 == 0x14c6) ||
       (((sVar9 = FUN_013c2590(param_7), param_5 != 0 && (sVar9 == 0x29a0)) &&
        (0x10 < *(ushort *)(param_5 + 2))))) {
      FUN_013d866c(param_1 + 100,param_2,param_3,param_4 & 1);
    }
    goto LAB_013d7cac;
  case 10:
    lVar25 = param_1 + 0xc;
    goto LAB_013d6a70;
  case 0xb:
    FUN_013d866c(param_1 + 0xc,param_2,param_3,param_4 & 1);
  case 0x40:
    lVar25 = param_1 + 0x28;
    goto LAB_013d6c7c;
  case 0xe:
    if ((uVar32 & 1) == 0) {
      FUN_018894c4(param_1 + 0x28,param_2,param_3,param_4 & 1);
    }
    else {
      FUN_013b7edc(&local_d0,param_1 + 0x28,0);
                    /* try { // try from 013d5f4c to 013d5f57 has its CatchHandler @ 013d82f0 */
      FUN_018863e8(&local_108,&local_d0);
      if ((local_d0 & 1) != 0) {
        operator.delete(local_c0);
      }
      uStack_c8 = uStack_100;
      local_d0 = local_108;
      local_c0 = local_f8;
                    /* try { // try from 013d5f78 to 013d5f9b has its CatchHandler @ 013d82f4 */
      FUN_013b0a6c(&local_d0,1,0);
      FUN_018894c4(&local_d0,param_2,param_3,1);
      if ((local_d0 & 1) != 0) {
        operator.delete(local_c0);
      }
    }
    FUN_013d863c(param_1 + 9,param_2,param_3,param_4 & 1);
    FUN_013d86d4(param_1 + 0x58,param_2,param_3,param_4 & 1);
    if ((param_4 & 1) == 0) {
      if (*(long *)(param_1 + 0x98) == 0) {
        *param_3 = *param_3 + 0x12;
      }
      else {
        FUN_0137724c(*(long *)(param_1 + 0x98),param_2 + *param_3);
        FUN_01377234(*(undefined8 *)(param_1 + 0x98),0xb4b4b4ff);
        lVar25 = *(long *)(param_1 + 0x98);
        *param_3 = *param_3 + 0x12;
        if ((lVar25 != 0) &&
           (((iVar12 = FUN_013771b0(lVar25,0), 3 < *(ushort *)(param_5 + 2) &&
             ((uVar32 = extraout_w10, iVar12 == 0x1650 || (iVar12 == 0x273c)))) ||
            ((*(long *)(param_1 + 0x98) != 0 &&
             (((iVar12 = FUN_013771b0(*(long *)(param_1 + 0x98),1), 3 < *(ushort *)(param_5 + 2) &&
               ((uVar32 = extraout_w10_00, iVar12 == 0x1650 || (iVar12 == 0x273c)))) ||
              ((*(long *)(param_1 + 0x98) != 0 &&
               (((iVar12 = FUN_013771b0(*(long *)(param_1 + 0x98),2), 3 < *(ushort *)(param_5 + 2)
                 && ((uVar32 = extraout_w10_01, iVar12 == 0x1650 || (iVar12 == 0x273c)))) ||
                ((*(long *)(param_1 + 0x98) != 0 &&
                 (((iVar12 = FUN_013771b0(*(long *)(param_1 + 0x98),3), 3 < *(ushort *)(param_5 + 2)
                   && ((uVar32 = extraout_w10_02, iVar12 == 0x1650 || (iVar12 == 0x273c)))) ||
                  ((*(long *)(param_1 + 0x98) != 0 &&
                   (((iVar12 = FUN_013771b0(*(long *)(param_1 + 0x98),4),
                     3 < *(ushort *)(param_5 + 2) &&
                     ((uVar32 = extraout_w10_03, iVar12 == 0x1650 || (iVar12 == 0x273c)))) ||
                    ((*(long *)(param_1 + 0x98) != 0 &&
                     (((iVar12 = FUN_013771b0(*(long *)(param_1 + 0x98),5),
                       3 < *(ushort *)(param_5 + 2) &&
                       ((uVar32 = extraout_w10_04, iVar12 == 0x1650 || (iVar12 == 0x273c)))) ||
                      ((*(long *)(param_1 + 0x98) != 0 &&
                       (((iVar12 = FUN_013771b0(*(long *)(param_1 + 0x98),6),
                         3 < *(ushort *)(param_5 + 2) &&
                         ((uVar32 = extraout_w10_05, iVar12 == 0x1650 || (iVar12 == 0x273c)))) ||
                        ((*(long *)(param_1 + 0x98) != 0 &&
                         (((iVar12 = FUN_013771b0(*(long *)(param_1 + 0x98),7),
                           3 < *(ushort *)(param_5 + 2) &&
                           ((uVar32 = extraout_w10_06, iVar12 == 0x1650 || (iVar12 == 0x273c)))) ||
                          ((*(long *)(param_1 + 0x98) != 0 &&
                           ((iVar12 = FUN_013771b0(*(long *)(param_1 + 0x98),8),
                            3 < *(ushort *)(param_5 + 2) &&
                            ((uVar32 = extraout_w10_07, iVar12 == 0x273c || (iVar12 == 0x1650)))))))
                          ))))))))))))))))))))))))))))))) {
          if (param_2 != 0) {
            uVar32 = *(uint *)(param_2 + *param_3);
          }
          iVar12 = *param_3 + 4;
          *param_3 = iVar12;
          lVar25 = *(long *)(param_1 + 0x98);
          if (lVar25 != 0) {
            *(uint *)(lVar25 + 0x28) = *(uint *)(lVar25 + 0x28) | uVar32;
            iVar12 = *param_3;
          }
          if (param_2 != 0) {
            uVar32 = *(uint *)(param_2 + iVar12);
          }
          *param_3 = iVar12 + 4;
          if (lVar25 != 0) {
            *(uint *)(lVar25 + 0x2c) = *(uint *)(lVar25 + 0x2c) | uVar32;
          }
        }
      }
    }
    else {
      uStack_c8 = uStack_c8 & 0xffffffffffffff00;
      local_d0 = 0;
      if (*(long *)(param_1 + 0x98) != 0) {
        FUN_01377220(*(long *)(param_1 + 0x98),&local_d0);
        FUN_01377234(*(undefined8 *)(param_1 + 0x98),0xb4b4b4ff);
      }
      FUN_01889714(&local_d0,param_2,0x12,param_3,1);
      if ((3 < *(ushort *)(param_5 + 2)) &&
         (((((((short)local_d0 == 0x1650 || ((short)local_d0 == 0x273c)) ||
             (local_d0._2_2_ == 0x1650)) ||
            ((local_d0._2_2_ == 0x273c || (local_d0._4_2_ == 0x1650)))) ||
           (((local_d0._4_2_ == 0x273c || ((local_d0._6_2_ == 0x1650 || (local_d0._6_2_ == 0x273c)))
             ) || ((short)uStack_c8 == 0x1650)))) ||
          ((((((short)uStack_c8 == 0x273c || (uStack_c8._2_2_ == 0x1650)) ||
             (uStack_c8._2_2_ == 0x273c)) ||
            (((uStack_c8._4_2_ == 0x1650 || (uStack_c8._4_2_ == 0x273c)) ||
             ((uStack_c8._6_2_ == 0x1650 ||
              ((uStack_c8._6_2_ == 0x273c || ((short)local_c0 == 0x273c)))))))) ||
           ((short)local_c0 == 0x1650)))))) {
        lVar25 = *(long *)(param_1 + 0x98);
        if (lVar25 == 0) {
          uVar11 = 0;
          uVar19 = 0;
        }
        else {
          uVar11 = *(undefined4 *)(lVar25 + 0x28);
          uVar19 = *(undefined4 *)(lVar25 + 0x2c);
        }
        if (param_2 == 0) {
          iVar12 = *param_3 + 4;
          *param_3 = iVar12;
        }
        else {
          *(undefined4 *)(param_2 + *param_3) = uVar11;
          iVar12 = *param_3;
          *param_3 = iVar12 + 4;
          *(undefined4 *)(param_2 + (iVar12 + 4)) = uVar19;
          iVar12 = *param_3;
        }
        *param_3 = iVar12 + 4;
      }
    }
    break;
  case 0xf:
  case 0x1b:
  case 0x26:
  case 0x27:
  case 0x32:
  case 0x39:
    goto switchD_013d5a8c_caseD_f;
  case 0x12:
  case 0x1a:
    FUN_013d863c(param_1 + 9,param_2,param_3,param_4 & 1);
    goto switchD_013d5a8c_caseD_f;
  case 0x13:
    if ((param_4 & 1) == 0) {
      iVar12 = *param_3;
      if (*(long *)(param_1 + 0x98) != 0) {
        FUN_0137724c(*(long *)(param_1 + 0x98),param_2 + iVar12);
        iVar12 = *param_3;
      }
      *param_3 = iVar12 + 0x12;
      FUN_0112a560();
      FUN_0152f430();
      uVar11 = FUN_01530498();
      *(undefined4 *)(param_1 + 0x58) = uVar11;
    }
    else {
      uStack_c8 = uStack_c8 & 0xffffffffffffff00;
      local_d0 = 0;
      if (*(long *)(param_1 + 0x98) != 0) {
        FUN_01377220(*(long *)(param_1 + 0x98),&local_d0);
      }
      FUN_01889714(&local_d0,param_2,0x12,param_3,1);
    }
    break;
  case 0x14:
    FUN_018894c4(param_1 + 0x10,param_2,param_3,param_4 & 1);
  case 0x33:
    if ((param_6 & 1) == 0) goto switchD_013d5a8c_caseD_20;
    break;
  case 0x15:
    FUN_018894c4(param_1 + 0x10,param_2,param_3,param_4 & 1);
    if ((param_4 & 1) == 0) {
      *(undefined4 *)(param_1 + 0xc) = 0;
    }
    goto switchD_013d5a8c_caseD_4;
  case 0x16:
    if ((param_4 & 1) == 0) {
      *(undefined4 *)(param_1 + 0xc) = 0;
    }
    break;
  case 0x17:
    FUN_013d866c(param_1 + 0xc,param_2,param_3,param_4 & 1);
    *(undefined4 *)(param_1 + 0x58) = 0;
    break;
  case 0x18:
    if ((((uVar32 & 1) == 0) || (-1 < *(int *)(param_1 + 0xc))) ||
       ((uint)-*(int *)(param_1 + 0xc) <= *(uint *)(param_1 + 0x5c))) {
      FUN_013d86d4(param_1 + 0x58,param_2,param_3,param_4 & 1);
    }
    else {
      iVar12 = *param_3;
      if (param_2 != 0) {
        *(undefined4 *)(param_2 + iVar12) = 0;
        iVar12 = *param_3;
      }
      *param_3 = iVar12 + 4;
    }
    FUN_013d866c(param_1 + 0xc,param_2,param_3,param_4 & 1);
    if ((param_6 & 1) == 0) {
      FUN_013d86d4(param_1 + 0x5c,param_2,param_3,param_4 & 1);
      FUN_013d866c(param_1 + 100,param_2,param_3,param_4 & 1);
      if ((param_7 != 0) && (((param_4 ^ 1) & (uint)(0x1d < DAT_02394224)) != 0)) {
        if (*(int *)(param_1 + 0x5c) == 0) {
          FUN_013c07c4(param_7,0x40);
        }
        else {
          FUN_013c07f0(param_7,0x40);
        }
        if (*(int *)(param_1 + 100) < 1) {
          FUN_013c07c4(param_7,0x200);
        }
        else {
          FUN_013c07f0();
        }
        goto LAB_013d7cac;
      }
    }
    break;
  case 0x19:
    FUN_013d863c(param_1 + 9,param_2,param_3,param_4 & 1);
    goto switchD_013d5a8c_caseD_20;
  case 0x1c:
    FUN_013d863c(param_1 + 9,param_2,param_3,param_4 & 1);
switchD_013d5a8c_caseD_4:
    FUN_013d86d4(param_1 + 0x5c,param_2,param_3,param_4 & 1);
    lVar25 = param_1 + 0x60;
    goto LAB_013d7c94;
  case 0x1d:
    if ((param_4 & 1) == 0) {
      FUN_0112a560();
      FUN_0152f430();
      uVar11 = FUN_01530498();
      *(undefined4 *)(param_1 + 0x58) = uVar11;
      *(undefined4 *)(param_1 + 0x5c) = 600;
    }
    break;
  case 0x1e:
    FUN_013d863c(param_1 + 0x60,param_2,param_3,param_4 & 1);
    puVar13 = (undefined4 *)(param_1 + 0xc);
    goto LAB_013d5a98;
  case 0x1f:
    FUN_013d863c(param_1 + 9,param_2,param_3,param_4 & 1);
    FUN_018894c4(param_1 + 0x10,param_2,param_3,param_4 & 1);
    FUN_013d86d4(param_1 + 0x5c,param_2,param_3,param_4 & 1);
    FUN_013d866c(param_1 + 100,param_2,param_3,param_4 & 1);
    FUN_013d866c(param_1 + 0xc,param_2,param_3,param_4 & 1);
    FUN_013d863c(param_1 + 0x60,param_2,param_3,param_4 & 1);
    if (*(long *)(param_1 + 0xa8) != 0) {
      FUN_013d86d4(*(long *)(param_1 + 0xa8),param_2,param_3,param_4 & 1);
      FUN_013d86d4(*(long *)(param_1 + 0xa8) + 4,param_2,param_3,param_4 & 1);
      FUN_013d86d4(*(long *)(param_1 + 0xa8) + 8,param_2,param_3,param_4 & 1);
      lVar25 = *(long *)(param_1 + 0xa8) + 0xc;
      goto LAB_013d6198;
    }
    break;
  case 0x20:
    goto switchD_013d5a8c_caseD_20;
  case 0x21:
    if (((param_7 == 0) || ((param_6 & 1) == 0)) || (sVar9 = FUN_013c2590(param_7), sVar9 == 0xd42))
    goto LAB_013d6c78;
    goto LAB_013d7cac;
  case 0x22:
    if ((param_6 & 1) == 0) {
      FUN_013d86d4(param_1 + 0x5c,param_2,param_3,param_4 & 1);
      goto switchD_013d5a8c_caseD_28;
    }
    break;
  case 0x23:
switchD_013d5a8c_caseD_23:
    FUN_013d866c(param_1 + 100,param_2,param_3,param_4 & 1);
LAB_013d6c78:
    lVar25 = param_1 + 0x10;
    goto LAB_013d6c7c;
  case 0x24:
    FUN_018894c4(param_1 + 0x10,param_2,param_3,param_4 & 1);
    lVar25 = param_1 + 100;
    goto LAB_013d6170;
  case 0x25:
    FUN_018894c4(param_1 + 0x10,param_2,param_3,param_4 & 1);
    plVar34 = (long *)(param_1 + 0x80);
    local_d0 = CONCAT44(local_d0._4_4_,(int)((ulong)(*(long *)(param_1 + 0x88) - *plVar34) >> 2));
    FUN_013d866c(&local_d0,param_2,param_3,param_4 & 1);
    FUN_013d86d4(param_1 + 0x5c,param_2,param_3,param_4 & 1);
    if ((param_4 & 1) == 0) {
      FUN_013d86a8(plVar34,(long)(int)local_d0);
    }
    if (0 < (int)local_d0) {
      FUN_01889714(*plVar34,param_2,(int)local_d0 << 2,param_3,param_4 & 1);
    }
    if (((param_5 != 0) && ((param_6 & 1) == 0)) && (0x17 < *(ushort *)(param_5 + 2))) {
      lVar25 = param_1 + 0x40;
      goto LAB_013d6c7c;
    }
    break;
  case 0x28:
  case 0x29:
  case 0x49:
  case 0x4e:
  case 0x4f:
    goto switchD_013d5a8c_caseD_28;
  case 0x2a:
    local_d0 = local_d0 & 0xffffffffffffff00;
    FUN_013d863c(&local_d0,param_2,param_3,param_4 & 1);
    if ((param_6 & 1) == 0) {
      FUN_013d863c(param_1 + 0x60,param_2,param_3,param_4 & 1);
      uVar18 = *(ushort *)(param_5 + 2);
      if (0x12 < uVar18) {
        FUN_013d866c(param_1 + 0xec,param_2,param_3,param_4 & 1);
        FUN_013d866c(param_1 + 0x114,param_2,param_3,param_4 & 1);
        FUN_013d866c(param_1 + 0x120,param_2,param_3,param_4 & 1);
        uVar18 = *(ushort *)(param_5 + 2);
      }
      if (0x11 < uVar18) {
        FUN_013d866c(param_1 + 0x13c,param_2,param_3,param_4 & 1);
      }
    }
    if (0x12 < param_8) {
      FUN_013d866c(param_1 + 0xe0,param_2,param_3,param_4 & 1);
      FUN_013d866c(param_1 + 0xe4,param_2,param_3,param_4 & 1);
      FUN_013d866c(param_1 + 0xe8,param_2,param_3,param_4 & 1);
      if (param_8 != 0x13) {
        lVar25 = param_1 + 0x11c;
        goto LAB_013d5c00;
      }
    }
    break;
  case 0x2b:
    FUN_013d866c(param_1 + 100,param_2,param_3,param_4 & 1);
    lVar25 = param_1 + 0xc;
LAB_013d6170:
    FUN_013d866c(lVar25,param_2,param_3,param_4 & 1);
    FUN_013d86d4(param_1 + 0x58,param_2,param_3,param_4 & 1);
switchD_013d5a8c_caseD_f:
    lVar25 = param_1 + 0x5c;
LAB_013d6198:
    FUN_013d86d4(lVar25,param_2,param_3,param_4 & 1);
    break;
  case 0x2c:
    FUN_013d863c(param_1 + 9,param_2,param_3,param_4 & 1);
  case 0x4d:
    lVar25 = param_1 + 0xc;
LAB_013d5c30:
    FUN_013d866c(lVar25,param_2,param_3,param_4 & 1);
switchD_013d5a8c_caseD_20:
    plVar34 = (long *)(param_1 + 0x80);
    local_d0 = CONCAT44(local_d0._4_4_,(int)((ulong)(*(long *)(param_1 + 0x88) - *plVar34) >> 2));
    FUN_013d866c(&local_d0,param_2,param_3,param_4 & 1);
    if ((param_4 & 1) == 0) {
      FUN_013d86a8(plVar34,(long)(int)local_d0);
    }
    if (0 < (int)local_d0) {
      FUN_01889714(*plVar34,param_2,(int)local_d0 << 2,param_3,param_4 & 1);
    }
    break;
  case 0x2d:
    if ((param_6 & 1) == 0) {
      FUN_018894c4(param_1 + 0x10,param_2,param_3,param_4 & 1);
      FUN_013d86d4(param_1 + 0x58,param_2,param_3,param_4 & 1);
      FUN_013d866c(param_1 + 100,param_2,param_3,param_4 & 1);
      FUN_013d86d4(param_1 + 0x5c,param_2,param_3,param_4 & 1);
      FUN_013d866c(param_1 + 0xc,param_2,param_3,param_4 & 1);
      FUN_013d863c(param_1 + 9,param_2,param_3,param_4 & 1);
    }
    if ((param_4 & 1) == 0) {
      *(undefined1 *)(param_1 + 0x60) = 0;
    }
    break;
  case 0x2f:
    FUN_018894c4(param_1 + 0x10,param_2,param_3,param_4 & 1);
    lVar25 = param_1 + 100;
LAB_013d6a70:
    FUN_013d866c(lVar25,param_2,param_3,param_4 & 1);
switchD_013d5a8c_caseD_8:
    lVar25 = param_1 + 0x60;
    goto LAB_013d7c94;
  case 0x30:
    FUN_018894c4(param_1 + 0x10,param_2,param_3,param_4 & 1);
    FUN_013d866c(param_1 + 100,param_2,param_3,param_4 & 1);
    FUN_013d86d4(param_1 + 0x5c,param_2,param_3,param_4 & 1);
    FUN_013d86d4(param_1 + 0x58,param_2,param_3,param_4 & 1);
    if ((param_4 & 1) == 0) {
      uVar22 = extraout_x1;
      if (param_2 != 0) {
        uVar22 = (ulong)*(uint *)(param_2 + *param_3);
      }
      iVar12 = *param_3 + 4;
      *param_3 = iVar12;
      if (*(long *)(param_1 + 0x98) != 0) {
        FUN_01377234(*(long *)(param_1 + 0x98),uVar22);
        iVar12 = *param_3;
        uVar22 = extraout_x1_00;
      }
      if (param_2 != 0) {
        uVar32 = (uint)*(ushort *)(param_2 + iVar12);
      }
      iVar12 = iVar12 + 2;
      *param_3 = iVar12;
      if (*(long *)(param_1 + 0x98) != 0) {
        FUN_0137720c(*(long *)(param_1 + 0x98),4,uVar32 & 0xffff);
        iVar12 = *param_3;
        uVar22 = extraout_x1_01;
      }
      if (param_2 != 0) {
        uVar32 = (uint)*(ushort *)(param_2 + iVar12);
      }
      iVar12 = iVar12 + 2;
      *param_3 = iVar12;
      if (*(long *)(param_1 + 0x98) != 0) {
        FUN_0137720c(*(long *)(param_1 + 0x98),0,uVar32 & 0xffff);
        iVar12 = *param_3;
        uVar22 = extraout_x1_02;
      }
      if (param_2 != 0) {
        uVar32 = (uint)*(ushort *)(param_2 + iVar12);
      }
      *param_3 = iVar12 + 2;
      if (*(long *)(param_1 + 0x98) != 0) {
        FUN_0137720c(*(long *)(param_1 + 0x98),7,uVar32 & 0xffff);
        uVar22 = extraout_x1_03;
      }
      uVar18 = *(ushort *)(param_5 + 2);
      if (3 < uVar18) {
        if (*(long *)(param_1 + 0x98) != 0) {
          iVar12 = FUN_013771b0(*(long *)(param_1 + 0x98),4);
          uVar18 = *(ushort *)(param_5 + 2);
          if ((uVar18 < 4) ||
             ((uVar22 = extraout_x1_04, uVar32 = extraout_w11, iVar12 != 0x1650 &&
              (iVar12 != 0x273c)))) {
            iVar12 = FUN_013771b0(*(undefined8 *)(param_1 + 0x98),0);
            uVar18 = *(ushort *)(param_5 + 2);
            if ((uVar18 < 4) ||
               ((uVar22 = extraout_x1_05, uVar32 = extraout_w11_00, iVar12 != 0x1650 &&
                (iVar12 != 0x273c)))) {
              iVar12 = FUN_013771b0(*(undefined8 *)(param_1 + 0x98),7);
              uVar18 = *(ushort *)(param_5 + 2);
              if (uVar18 < 4) goto LAB_013d81dc;
              uVar22 = extraout_x1_06;
              uVar32 = extraout_w11_01;
              if ((iVar12 != 0x273c) && (iVar12 != 0x1650)) goto LAB_013d81b0;
            }
          }
          if (param_2 != 0) {
            uVar32 = *(uint *)(param_2 + *param_3);
          }
          iVar12 = *param_3 + 4;
          *param_3 = iVar12;
          lVar25 = *(long *)(param_1 + 0x98);
          if (lVar25 != 0) {
            *(uint *)(lVar25 + 0x28) = *(uint *)(lVar25 + 0x28) | uVar32;
            iVar12 = *param_3;
          }
          if (param_2 != 0) {
            uVar32 = *(uint *)(param_2 + iVar12);
          }
          *param_3 = iVar12 + 4;
          if (lVar25 != 0) {
            *(uint *)(lVar25 + 0x2c) = *(uint *)(lVar25 + 0x2c) | uVar32;
          }
        }
LAB_013d81b0:
        if (8 < uVar18) {
          if (param_2 != 0) {
            uVar22 = (ulong)*(uint *)(param_2 + *param_3);
          }
          *param_3 = *param_3 + 4;
          if (*(long *)(param_1 + 0x98) != 0) {
            FUN_013771a8(*(long *)(param_1 + 0x98),uVar22);
          }
        }
      }
LAB_013d81dc:
      if (((0x16 < param_8) && (*(long *)(param_1 + 0x98) != 0)) &&
         (iVar12 = FUN_013771b0(*(long *)(param_1 + 0x98),0), iVar12 == 0x329e)) {
        FUN_018894c4(param_1 + 0x28,param_2,param_3,0);
      }
    }
    else {
      if (*(long *)(param_1 + 0x98) == 0) {
        local_d0 = 0;
        uStack_c8 = 0;
        uVar11 = 0xffffffff;
        local_c0 = (void *)((ulong)local_c0 & 0xffffffffffff0000);
      }
      else {
        FUN_01377220(*(long *)(param_1 + 0x98),&local_d0);
        if (*(long *)(param_1 + 0x98) == 0) {
          uVar11 = 0xffffffff;
        }
        else {
          uVar11 = FUN_01377188();
        }
      }
      if (param_2 == 0) {
        iVar12 = *param_3 + 8;
        *param_3 = iVar12;
      }
      else {
        *(undefined4 *)(param_2 + *param_3) = uVar11;
        iVar12 = *param_3;
        *param_3 = iVar12 + 4;
        *(short *)(param_2 + (iVar12 + 4)) = (short)uStack_c8;
        iVar12 = *param_3;
        *param_3 = iVar12 + 2;
        *(short *)(param_2 + (iVar12 + 2)) = (short)local_d0;
        iVar12 = *param_3;
        *param_3 = iVar12 + 2;
        *(short *)(param_2 + (iVar12 + 2)) = uStack_c8._6_2_;
        iVar12 = *param_3;
      }
      iVar12 = iVar12 + 2;
      *param_3 = iVar12;
      uVar18 = *(ushort *)(param_5 + 2);
      if (3 < uVar18) {
        if (((((short)uStack_c8 == 0x1650) || ((short)uStack_c8 == 0x273c)) ||
            (((short)local_d0 == 0x1650 ||
             (((short)local_d0 == 0x273c || (uStack_c8._6_2_ == 0x273c)))))) ||
           (uStack_c8._6_2_ == 0x1650)) {
          lVar25 = *(long *)(param_1 + 0x98);
          if (lVar25 == 0) {
            uVar11 = 0;
          }
          else {
            uVar11 = *(undefined4 *)(lVar25 + 0x28);
          }
          if (param_2 != 0) {
            *(undefined4 *)(param_2 + iVar12) = uVar11;
            iVar12 = *param_3;
            lVar25 = *(long *)(param_1 + 0x98);
          }
          iVar12 = iVar12 + 4;
          *param_3 = iVar12;
          uVar11 = 0;
          if (lVar25 != 0) {
            uVar11 = *(undefined4 *)(lVar25 + 0x2c);
          }
          if (param_2 != 0) {
            *(undefined4 *)(param_2 + iVar12) = uVar11;
            iVar12 = *param_3;
          }
          iVar12 = iVar12 + 4;
          *param_3 = iVar12;
          uVar18 = *(ushort *)(param_5 + 2);
        }
        if (8 < uVar18) {
          uVar11 = 0;
          if (*(long *)(param_1 + 0x98) != 0) {
            uVar11 = FUN_013771a0();
            iVar12 = *param_3;
          }
          if (param_2 != 0) {
            *(undefined4 *)(param_2 + iVar12) = uVar11;
            iVar12 = *param_3;
          }
          *param_3 = iVar12 + 4;
        }
      }
      if ((0x16 < param_8) && ((short)local_d0 == 0x329e)) {
        FUN_018894c4(param_1 + 0x28,param_2,param_3,1);
      }
    }
    break;
  case 0x31:
    FUN_013d866c(param_1 + 100,param_2,param_3,param_4 & 1);
    FUN_013d866c(param_1 + 0xc,param_2,param_3,param_4 & 1);
    goto switchD_013d5a8c_caseD_42;
  case 0x34:
    if ((param_6 & 1) == 0) {
      FUN_013d863c(param_1 + 9,param_2,param_3,param_4 & 1);
      FUN_013d863c(param_1 + 0x60,param_2,param_3,param_4 & 1);
      FUN_013d866c(param_1 + 100,param_2,param_3,param_4 & 1);
      if (*(byte *)(param_1 + 0x60) < 2) {
        uVar17 = 2;
LAB_013d7988:
        *(undefined1 *)(param_1 + 0x60) = uVar17;
      }
      else if (0x14 < *(byte *)(param_1 + 0x60)) {
        uVar17 = 0x14;
        goto LAB_013d7988;
      }
      if ((int)*(uint *)(param_1 + 100) < 10) {
        *(undefined4 *)(param_1 + 100) = 10;
      }
      else if (0xfa < *(uint *)(param_1 + 100)) {
        *(undefined4 *)(param_1 + 100) = 0xfa;
      }
    }
    break;
  case 0x35:
    if ((param_6 & 1) != 0) {
      FUN_013d866c(param_1 + 100,param_2,param_3,param_4 & 1);
      puVar13 = (undefined4 *)(param_1 + 0xc);
      goto LAB_013d5a98;
    }
    break;
  case 0x36:
    FUN_018894c4(param_1 + 0x10,param_2,param_3,param_4 & 1);
    *(undefined4 *)(param_1 + 0x58) = 0;
    break;
  case 0x37:
    if ((param_6 & 1) != 0) {
      FUN_013d866c(param_1 + 100,param_2,param_3,param_4 & 1);
      plVar34 = (long *)(param_1 + 0x80);
      local_d0 = CONCAT44(local_d0._4_4_,(int)((ulong)(*(long *)(param_1 + 0x88) - *plVar34) >> 2));
      FUN_013d866c(&local_d0,param_2,param_3,param_4 & 1);
      if ((param_4 & 1) == 0) {
        FUN_013d86a8(plVar34,(long)(int)local_d0);
      }
      if (0 < (int)local_d0) {
        FUN_01889714(*plVar34,param_2,(int)local_d0 << 2,param_3,param_4 & 1);
      }
      FUN_013d86d4(param_1 + 0x5c,param_2,param_3,param_4 & 1);
      if ((param_5 != 0) && (0xd < *(ushort *)(param_5 + 2))) {
        FUN_013d8710(param_1 + 0x130,param_2,param_3,param_4 & 1);
      }
    }
    break;
  case 0x38:
    FUN_018894c4(param_1 + 0x28,param_2,param_3,param_4 & 1);
    goto switchD_013d5a8c_caseD_28;
  case 0x3a:
    if ((param_6 & 1) == 0) {
      FUN_013d863c(param_1 + 0x60,param_2,param_3,param_4 & 1);
      goto switchD_013d5a8c_caseD_23;
    }
    break;
  case 0x3b:
    if ((param_6 & 1) == 0) {
      FUN_018894c4(param_1 + 0x28,param_2,param_3,param_4 & 1);
      pbVar14 = (byte *)(param_1 + 0x10);
      goto LAB_013d7180;
    }
    break;
  case 0x3c:
    FUN_013d866c(param_1 + 100,param_2,param_3,param_4 & 1);
    lVar25 = param_1 + 0x68;
    goto LAB_013d7c94;
  case 0x3d:
    if (*(long *)(param_1 + 0xb0) != 0) {
      FUN_013d866c(*(long *)(param_1 + 0xb0) + 0xc,param_2,param_3,param_4 & 1);
      FUN_013d874c(*(long *)(param_1 + 0xb0) + 0x10,param_2,param_3,param_4 & 1);
      FUN_013d874c(*(long *)(param_1 + 0xb0) + 0x11,param_2,param_3,param_4 & 1);
      FUN_013d866c(*(long *)(param_1 + 0xb0) + 8,param_2,param_3,param_4 & 1);
      FUN_013d86d4(*(undefined8 *)(param_1 + 0xb0),param_2,param_3,param_4 & 1);
      FUN_013d86d4(*(long *)(param_1 + 0xb0) + 4,param_2,param_3,param_4 & 1);
      FUN_013d86d4(*(long *)(param_1 + 0xb0) + 0x14,param_2,param_3,param_4 & 1);
      FUN_013d86d4(*(long *)(param_1 + 0xb0) + 0x18,param_2,param_3,param_4 & 1);
      FUN_013d86d4(*(long *)(param_1 + 0xb0) + 0x1c,param_2,param_3,param_4 & 1);
      FUN_013d86d4(*(long *)(param_1 + 0xb0) + 0x20,param_2,param_3,param_4 & 1);
      FUN_013d874c(*(long *)(param_1 + 0xb0) + 0x24,param_2,param_3,param_4 & 1);
    }
    break;
  case 0x3e:
    if (*(long *)(param_1 + 0xb8) != 0) {
      FUN_013d866c(*(long *)(param_1 + 0xb8),param_2,param_3,param_4 & 1);
      FUN_013d866c(*(long *)(param_1 + 0xb8) + 4,param_2,param_3,param_4 & 1);
      FUN_013d874c(*(long *)(param_1 + 0xb8) + 8,param_2,param_3,param_4 & 1);
      FUN_013d874c(*(long *)(param_1 + 0xb8) + 9,param_2,param_3,param_4 & 1);
      if ((param_6 & 1) != 0) {
        uVar11 = 0;
        if (**(int **)(param_1 + 0xb8) != 0) {
          uVar11 = FUN_013a4208();
        }
        puVar13 = (undefined4 *)(param_1 + 100);
        *puVar13 = uVar11;
        goto LAB_013d5a98;
      }
    }
    break;
  case 0x3f:
    plVar34 = (long *)(param_1 + 0xc0);
    local_d0 = CONCAT44(local_d0._4_4_,
                        (int)((ulong)(*(long *)(param_1 + 200) - *plVar34) >> 3) * -0x33333333);
    FUN_013d866c(&local_d0,param_2,param_3,param_4 & 1);
    if ((param_4 & 1) == 0) {
      FUN_013d877c(plVar34,(long)(int)local_d0);
    }
    if (0 < (int)local_d0) {
      lVar33 = 0;
      lVar25 = 0;
      do {
        iVar12 = *param_3;
        if (param_2 == 0) {
          *param_3 = iVar12 + 9;
        }
        else if ((param_4 & 1) == 0) {
          *(undefined4 *)(*plVar34 + lVar33 + 0x20) = *(undefined4 *)(param_2 + iVar12);
          iVar12 = *param_3;
          *param_3 = iVar12 + 4;
          *(undefined1 *)(*plVar34 + lVar33 + 0x24) = *(undefined1 *)(param_2 + (iVar12 + 4));
          iVar12 = *param_3;
          *param_3 = iVar12 + 1;
          *(undefined4 *)(*plVar34 + lVar33 + 0x18) = *(undefined4 *)(param_2 + (iVar12 + 1));
          iVar12 = *param_3;
          *param_3 = iVar12 + 4;
          *(undefined4 *)(*plVar34 + lVar33 + 0x1c) = *(undefined4 *)(param_2 + (iVar12 + 4));
        }
        else {
          *(undefined4 *)(param_2 + iVar12) = *(undefined4 *)(*plVar34 + lVar33 + 0x20);
          iVar12 = *param_3;
          *param_3 = iVar12 + 4;
          *(undefined1 *)(param_2 + (iVar12 + 4)) = *(undefined1 *)(*plVar34 + lVar33 + 0x24);
          iVar12 = *param_3;
          *param_3 = iVar12 + 1;
          *(undefined4 *)(param_2 + (iVar12 + 1)) = *(undefined4 *)(*plVar34 + lVar33 + 0x18);
          iVar12 = *param_3;
          *param_3 = iVar12 + 4;
          *(undefined4 *)(param_2 + (iVar12 + 4)) = *(undefined4 *)(*plVar34 + lVar33 + 0x1c);
        }
        *param_3 = *param_3 + 4;
        FUN_018894c4(*plVar34 + lVar33,param_2,param_3,param_4 & 1);
        lVar25 = lVar25 + 1;
        lVar33 = lVar33 + 0x28;
      } while (lVar25 < (int)local_d0);
    }
    FUN_013d86d4(param_1 + 0x58,param_2,param_3,param_4 & 1);
    FUN_013d866c(param_1 + 100,param_2,param_3,param_4 & 1);
    break;
  case 0x43:
    lVar25 = param_1 + 100;
    goto LAB_013d5c30;
  case 0x44:
    FUN_013d866c(param_1 + 100,param_2,param_3,param_4 & 1);
    FUN_018894c4(param_1 + 0x40,param_2,param_3,param_4 & 1);
    FUN_018894c4(param_1 + 0x10,param_2,param_3,param_4 & 1);
    goto switchD_013d5a8c_caseD_20;
  case 0x45:
  case 0x46:
    FUN_013d866c(param_1 + 0x114,param_2,param_3,param_4 & 1);
    FUN_013d86d4(param_1 + 0x118,param_2,param_3,param_4 & 1);
    FUN_013d866c(param_1 + 100,param_2,param_3,param_4 & 1);
    if ((param_5 != 0) && (7 < *(ushort *)(param_5 + 2))) {
      puVar13 = (undefined4 *)(param_1 + 0x120);
      goto LAB_013d5a98;
    }
    break;
  case 0x47:
    FUN_013d866c(param_1 + 0x114,param_2,param_3,param_4 & 1);
    FUN_013d86d4(param_1 + 0x118,param_2,param_3,param_4 & 1);
    FUN_013d866c(param_1 + 100,param_2,param_3,param_4 & 1);
    if ((param_5 != 0) && (7 < *(ushort *)(param_5 + 2))) {
      FUN_013d866c(param_1 + 0x120,param_2,param_3,param_4 & 1);
    }
    if (*(long *)(param_1 + 0xb8) != 0) {
      FUN_013d866c(*(long *)(param_1 + 0xb8),param_2,param_3,param_4 & 1);
      FUN_013d866c(*(long *)(param_1 + 0xb8) + 4,param_2,param_3,param_4 & 1);
      FUN_013d874c(*(long *)(param_1 + 0xb8) + 8,param_2,param_3,param_4 & 1);
      FUN_013d874c(*(long *)(param_1 + 0xb8) + 9,param_2,param_3,param_4 & 1);
    }
    FUN_013d866c(param_1 + 0xc,param_2,param_3,param_4 & 1);
    puVar13 = (undefined4 *)(param_1 + 0x11c);
    goto LAB_013d5a98;
  case 0x48:
    FUN_013d866c(param_1 + 0x124,param_2,param_3,param_4 & 1);
    FUN_013d866c(param_1 + 0x128,param_2,param_3,param_4 & 1);
    puVar13 = (undefined4 *)(param_1 + 300);
    goto LAB_013d5a98;
  case 0x4a:
    if ((param_6 & 1) == 0) {
      FUN_018894c4(param_1 + 0x10,param_2,param_3,param_4 & 1);
      FUN_018894c4(param_1 + 0x28,param_2,param_3,param_4 & 1);
      FUN_018894c4(param_1 + 0x40,param_2,param_3,param_4 & 1);
    }
    *(undefined4 *)(param_1 + 0x58) = 0;
    break;
  case 0x4b:
    FUN_013d866c(param_1 + 100,param_2,param_3,param_4 & 1);
    lVar25 = param_1 + 0x40;
LAB_013d6c7c:
    FUN_018894c4(lVar25,param_2,param_3,param_4 & 1);
    break;
  case 0x4c:
    if (*(long *)(param_1 + 0xd8) != 0) {
      if ((param_4 & 1) == 0) {
        iVar12 = 0;
        uVar22 = param_7;
        uVar32 = param_6;
        do {
          puVar13 = (undefined4 *)FUN_0137385c(*(undefined8 *)(param_1 + 0xd8),iVar12);
          iVar38 = *param_3;
          if (param_2 == 0) {
            *param_3 = iVar38 + 4;
            *puVar13 = local_154;
            iVar38 = *param_3;
            puVar13[4] = uStack_158;
            *(bool *)(puVar13 + 5) = local_15c != 0;
            puVar13[1] = unaff_s8;
            puVar13[2] = unaff_s9;
            *(bool *)((long)puVar13 + 0x15) = local_160 != 0;
            puVar13[3] = unaff_s10;
            puVar13[6] = local_164;
            puVar13[7] = unaff_s11;
            *param_3 = iVar38 + 0x24;
            puVar13[9] = uStack_168;
            iVar38 = *param_3;
            puVar13[0xb] = unaff_s12;
            *(bool *)(puVar13 + 10) = local_16c != 0;
            puVar13[0x18] = unaff_s13;
            puVar13[8] = uStack_170;
            *(bool *)(puVar13 + 0x19) = local_174 != 0;
            *param_3 = iVar38 + 0x18;
            puVar13[0x1a] = local_178;
            *param_3 = *param_3 + 4;
            puVar13[0x1b] = local_17c;
            *param_3 = *param_3 + 4;
            puVar13[0x1c] = local_180;
            *param_3 = *param_3 + 4;
            puVar13[0x1d] = local_184;
            iVar38 = *param_3;
            *(bool *)(puVar13 + 0x1e) = local_188 != 0;
            *param_3 = iVar38 + 8;
            puVar13[0x1f] = local_18c;
            iVar38 = *param_3;
            puVar13[0x20] = unaff_s14;
            puVar13[0x21] = unaff_s15;
            *param_3 = iVar38 + 0xc;
            puVar13[0x23] = uStack_190;
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(bool *)(puVar13 + 0x2b) = local_194 != 0;
          }
          else {
            local_154 = *(undefined4 *)(param_2 + iVar38);
            *param_3 = iVar38 + 4;
            *puVar13 = local_154;
            iVar38 = *param_3;
            unaff_s8 = *(undefined4 *)(param_2 + iVar38);
            *param_3 = iVar38 + 4;
            puVar13[1] = unaff_s8;
            unaff_s9 = *(undefined4 *)(param_2 + (iVar38 + 4));
            *param_3 = iVar38 + 8;
            puVar13[2] = unaff_s9;
            unaff_s10 = *(undefined4 *)(param_2 + (iVar38 + 8));
            *param_3 = iVar38 + 0xc;
            puVar13[3] = unaff_s10;
            uStack_158 = *(undefined4 *)(param_2 + (iVar38 + 0xc));
            *param_3 = iVar38 + 0x10;
            puVar13[4] = uStack_158;
            local_15c = *(int *)(param_2 + (iVar38 + 0x10));
            *param_3 = iVar38 + 0x14;
            *(bool *)(puVar13 + 5) = local_15c != 0;
            local_160 = *(int *)(param_2 + (iVar38 + 0x14));
            *param_3 = iVar38 + 0x18;
            *(bool *)((long)puVar13 + 0x15) = local_160 != 0;
            local_164 = *(undefined4 *)(param_2 + (iVar38 + 0x18));
            *param_3 = iVar38 + 0x1c;
            puVar13[6] = local_164;
            unaff_s11 = *(undefined4 *)(param_2 + (iVar38 + 0x1c));
            *param_3 = iVar38 + 0x20;
            puVar13[7] = unaff_s11;
            uStack_168 = *(undefined4 *)(param_2 + (iVar38 + 0x20));
            *param_3 = iVar38 + 0x24;
            puVar13[9] = uStack_168;
            iVar38 = *param_3;
            local_16c = *(int *)(param_2 + iVar38);
            *param_3 = iVar38 + 4;
            *(bool *)(puVar13 + 10) = local_16c != 0;
            unaff_s12 = *(undefined4 *)(param_2 + (iVar38 + 4));
            *param_3 = iVar38 + 8;
            puVar13[0xb] = unaff_s12;
            uStack_170 = *(undefined4 *)(param_2 + (iVar38 + 8));
            *param_3 = iVar38 + 0xc;
            puVar13[8] = uStack_170;
            unaff_s13 = *(undefined4 *)(param_2 + (iVar38 + 0xc));
            *param_3 = iVar38 + 0x10;
            puVar13[0x18] = unaff_s13;
            local_174 = *(int *)(param_2 + (iVar38 + 0x10));
            *param_3 = iVar38 + 0x14;
            *(bool *)(puVar13 + 0x19) = local_174 != 0;
            local_178 = *(undefined4 *)(param_2 + (iVar38 + 0x14));
            *param_3 = iVar38 + 0x18;
            puVar13[0x1a] = local_178;
            local_17c = *(undefined4 *)(param_2 + *param_3);
            *param_3 = *param_3 + 4;
            puVar13[0x1b] = local_17c;
            local_180 = *(undefined4 *)(param_2 + *param_3);
            *param_3 = *param_3 + 4;
            puVar13[0x1c] = local_180;
            local_184 = *(undefined4 *)(param_2 + *param_3);
            *param_3 = *param_3 + 4;
            puVar13[0x1d] = local_184;
            iVar38 = *param_3;
            local_188 = *(int *)(param_2 + iVar38);
            *param_3 = iVar38 + 4;
            *(bool *)(puVar13 + 0x1e) = local_188 != 0;
            local_18c = *(undefined4 *)(param_2 + (iVar38 + 4));
            *param_3 = iVar38 + 8;
            puVar13[0x1f] = local_18c;
            iVar38 = *param_3;
            unaff_s14 = *(undefined4 *)(param_2 + iVar38);
            *param_3 = iVar38 + 4;
            puVar13[0x20] = unaff_s14;
            unaff_s15 = *(undefined4 *)(param_2 + (iVar38 + 4));
            *param_3 = iVar38 + 8;
            puVar13[0x21] = unaff_s15;
            uStack_190 = *(undefined4 *)(param_2 + (iVar38 + 8));
            *param_3 = iVar38 + 0xc;
            puVar13[0x23] = uStack_190;
            iVar38 = *param_3;
            local_194 = *(int *)(param_2 + iVar38);
            *param_3 = iVar38 + 4;
            *(bool *)(puVar13 + 0x2b) = local_194 != 0;
            local_11c = *(int *)(param_2 + (iVar38 + 4));
          }
          *param_3 = iVar38 + 8;
          puVar20 = (undefined8 *)(puVar13 + 0x24);
          *(uint **)(puVar13 + 0x26) = (uint *)*puVar20;
          if (0 < local_11c) {
            iVar38 = 0;
            puVar37 = (uint *)*puVar20;
            do {
              while( true ) {
                uVar36 = (uint)uVar22;
                iVar39 = *param_3;
                if (param_2 == 0) break;
                uVar32 = *(uint *)(param_2 + iVar39);
                *param_3 = iVar39 + 4;
                uVar36 = *(uint *)(param_2 + (iVar39 + 4));
                uVar22 = (ulong)uVar36;
                *param_3 = iVar39 + 8;
                puVar21 = *(uint **)(puVar13 + 0x28);
                if (puVar37 < puVar21) goto LAB_013d7784;
LAB_013d77e4:
                puVar35 = (uint *)*puVar20;
                lVar25 = (long)puVar37 - (long)puVar35 >> 3;
                uVar22 = lVar25 + 1;
                if (uVar22 >> 0x3d != 0) {
                  if (*(long *)(lVar6 + 0x28) == local_b0) {
                    /* WARNING: Subroutine does not return */
                    FUN_00dd35d0(puVar20);
                  }
                  goto LAB_013d8324;
                }
                uVar23 = (long)puVar21 - (long)puVar35 >> 2;
                if (uVar23 <= uVar22) {
                  uVar23 = uVar22;
                }
                if (0x7ffffffffffffff7 < (ulong)((long)puVar21 - (long)puVar35)) {
                  uVar23 = 0x1fffffffffffffff;
                }
                if (uVar23 == 0) {
                  puVar21 = (uint *)0x0;
                }
                else {
                  if (uVar23 >> 0x3d != 0) {
                    if (*(long *)(lVar6 + 0x28) == local_b0) {
                    /* WARNING: Subroutine does not return */
                      FUN_00dd196c();
                    }
                    goto LAB_013d8324;
                  }
                  puVar21 = operator.new(uVar23 << 3);
                }
                puVar2 = puVar21 + lVar25 * 2;
                *puVar2 = uVar32;
                puVar2[1] = uVar36;
                uVar22 = (ulong)uVar36;
                if (puVar35 != puVar37) {
                  uVar27 = ((long)puVar37 - (long)puVar35) - 8;
                  puVar24 = puVar35;
                  puVar26 = puVar21;
                  if ((0x37 < uVar27) &&
                     (((uint *)((long)puVar35 + (uVar27 & 0xfffffffffffffff8) + 8) <= puVar21 ||
                      ((uint *)((long)puVar21 + (uVar27 & 0xfffffffffffffff8) + 8) <= puVar35)))) {
                    uVar27 = (uVar27 >> 3) + 1;
                    uVar28 = uVar27 & 0x3ffffffffffffff8;
                    puVar24 = puVar35 + uVar28 * 2;
                    puVar26 = puVar21 + uVar28 * 2;
                    puVar29 = puVar21 + 8;
                    puVar30 = puVar35 + 8;
                    uVar31 = uVar28;
                    do {
                      uVar15 = *(undefined8 *)(puVar30 + -8);
                      uVar46 = *(undefined8 *)(puVar30 + -2);
                      uVar43 = *(undefined8 *)(puVar30 + -4);
                      uVar31 = uVar31 - 8;
                      uVar51 = *(undefined8 *)(puVar30 + 2);
                      uVar50 = *(undefined8 *)puVar30;
                      uVar49 = *(undefined8 *)(puVar30 + 6);
                      uVar48 = *(undefined8 *)(puVar30 + 4);
                      *(undefined8 *)(puVar29 + -6) = *(undefined8 *)(puVar30 + -6);
                      *(undefined8 *)(puVar29 + -8) = uVar15;
                      *(undefined8 *)(puVar29 + -2) = uVar46;
                      *(undefined8 *)(puVar29 + -4) = uVar43;
                      *(undefined8 *)(puVar29 + 2) = uVar51;
                      *(undefined8 *)puVar29 = uVar50;
                      *(undefined8 *)(puVar29 + 6) = uVar49;
                      *(undefined8 *)(puVar29 + 4) = uVar48;
                      puVar29 = puVar29 + 0x10;
                      puVar30 = puVar30 + 0x10;
                    } while (uVar31 != 0);
                    if (uVar27 == uVar28) goto LAB_013d7908;
                  }
                  do {
                    *puVar26 = *puVar24;
                    puVar29 = puVar24 + 1;
                    puVar24 = puVar24 + 2;
                    puVar26[1] = *puVar29;
                    puVar26 = puVar26 + 2;
                  } while (puVar24 != puVar37);
                }
LAB_013d7908:
                puVar37 = puVar2 + 2;
                *(uint **)(puVar13 + 0x24) = puVar21;
                *(uint **)(puVar13 + 0x26) = puVar37;
                *(uint **)(puVar13 + 0x28) = puVar21 + uVar23 * 2;
                if (puVar35 != (uint *)0x0) {
                  operator.delete(puVar35);
                }
                iVar38 = iVar38 + 1;
                *(uint **)(puVar13 + 0x26) = puVar37;
                if (iVar38 == local_11c) goto LAB_013d73c0;
              }
              *param_3 = iVar39 + 4;
              *param_3 = iVar39 + 8;
              puVar21 = *(uint **)(puVar13 + 0x28);
              if (puVar21 <= puVar37) goto LAB_013d77e4;
LAB_013d7784:
              *puVar37 = uVar32;
              puVar37[1] = (uint)uVar22;
              iVar38 = iVar38 + 1;
              *(uint **)(puVar13 + 0x26) = puVar37 + 2;
              puVar37 = puVar37 + 2;
            } while (iVar38 != local_11c);
          }
LAB_013d73c0:
          iVar12 = iVar12 + 1;
        } while (iVar12 != 3);
      }
      else {
        iVar12 = 0;
        do {
          puVar13 = (undefined4 *)FUN_0137385c(*(undefined8 *)(param_1 + 0xd8),iVar12);
          if (param_2 == 0) {
            iVar38 = *param_3 + 0x60;
            *param_3 = iVar38;
          }
          else {
            *(undefined4 *)(param_2 + *param_3) = *puVar13;
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[1];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[2];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[3];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[4];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(uint *)(param_2 + (iVar38 + 4)) = (uint)*(byte *)(puVar13 + 5);
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(uint *)(param_2 + (iVar38 + 4)) = (uint)*(byte *)((long)puVar13 + 0x15);
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[6];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[7];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[9];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(uint *)(param_2 + (iVar38 + 4)) = (uint)*(byte *)(puVar13 + 10);
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[0xb];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[8];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[0x18];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(uint *)(param_2 + (iVar38 + 4)) = (uint)*(byte *)(puVar13 + 0x19);
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[0x1a];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[0x1b];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[0x1c];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[0x1d];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(uint *)(param_2 + (iVar38 + 4)) = (uint)*(byte *)(puVar13 + 0x1e);
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[0x1f];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[0x20];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[0x21];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(undefined4 *)(param_2 + (iVar38 + 4)) = puVar13[0x23];
            iVar38 = *param_3;
            *param_3 = iVar38 + 4;
            *(uint *)(param_2 + (iVar38 + 4)) = (uint)*(byte *)(puVar13 + 0x2b);
            iVar38 = *param_3;
          }
          *param_3 = iVar38 + 4;
          uVar22 = *(long *)(puVar13 + 0x26) - *(long *)(puVar13 + 0x24);
          iVar39 = (int)(uVar22 >> 3);
          if (param_2 == 0) {
            iVar38 = iVar38 + 8;
            *param_3 = iVar38;
            if (0 < iVar39) {
              uVar23 = uVar22 >> 3 & 0x7fffffff;
              if (uVar23 < 8) {
                lVar25 = 0;
LAB_013d6554:
                iVar38 = iVar38 + ((uint)uVar22 & 0xfffffff8) + (int)lVar25 * -8;
                lVar25 = lVar25 - uVar23;
                do {
                  bVar8 = lVar25 != -1;
                  lVar25 = lVar25 + 1;
                } while (bVar8);
              }
              else {
                iVar40 = 0;
                iVar41 = 0;
                uVar27 = uVar22 >> 3 & 7;
                iVar42 = 0;
                iVar44 = 0;
                iVar45 = 0;
                iVar47 = 0;
                lVar25 = uVar23 - uVar27;
                iVar39 = 0;
                lVar33 = lVar25;
                do {
                  iVar38 = iVar38 + 8;
                  iVar39 = iVar39 + 8;
                  iVar40 = iVar40 + 8;
                  iVar41 = iVar41 + 8;
                  iVar42 = iVar42 + 8;
                  iVar44 = iVar44 + 8;
                  iVar45 = iVar45 + 8;
                  iVar47 = iVar47 + 8;
                  lVar33 = lVar33 + -8;
                } while (lVar33 != 0);
                iVar38 = iVar42 + iVar38 + iVar44 + iVar39 + iVar45 + iVar40 + iVar47 + iVar41;
                if (uVar27 != 0) goto LAB_013d6554;
              }
              *param_3 = iVar38;
            }
          }
          else {
            *(int *)(param_2 + (iVar38 + 4)) = iVar39;
            iVar38 = *param_3 + 4;
            *param_3 = iVar38;
            if (0 < iVar39) {
              uVar22 = uVar22 >> 3 & 0x7fffffff;
              lVar25 = 0;
              do {
                uVar22 = uVar22 - 1;
                puVar1 = (undefined4 *)(*(long *)(puVar13 + 0x24) + lVar25);
                lVar25 = lVar25 + 8;
                uVar11 = puVar1[1];
                *(undefined4 *)(param_2 + iVar38) = *puVar1;
                iVar38 = *param_3;
                *param_3 = iVar38 + 4;
                *(undefined4 *)(param_2 + (iVar38 + 4)) = uVar11;
                iVar38 = *param_3 + 4;
                *param_3 = iVar38;
              } while (uVar22 != 0);
            }
          }
          iVar12 = iVar12 + 1;
        } while (iVar12 != 3);
      }
    }
    break;
  case 0x50:
    lVar25 = param_1 + 100;
LAB_013d5c00:
    FUN_013d866c(lVar25,param_2,param_3,param_4 & 1);
    lVar25 = param_1 + 0x118;
    goto LAB_013d6198;
  case 0x51:
    FUN_013d866c(param_1 + 0xc,param_2,param_3,param_4 & 1);
switchD_013d5a8c_caseD_28:
    puVar13 = (undefined4 *)(param_1 + 100);
LAB_013d5a98:
    FUN_013d866c(puVar13,param_2,param_3,param_4 & 1);
  }
  if (param_7 == 0) goto LAB_013d7ea0;
LAB_013d7cac:
  uVar15 = FUN_0139a6e4();
  uVar10 = FUN_013c2590(param_7);
  piVar16 = (int *)FUN_0139ad20(uVar15,uVar10);
  if (piVar16 == (int *)0x0) goto LAB_013d7ea0;
  if ((*(byte *)((long)piVar16 + 0x65) >> 1 & 1) == 0) {
    if (((param_5 != 0) && (*piVar16 == 0x1992)) && (4 < *(ushort *)(param_5 + 2))) {
      if (param_2 == 0) {
        *param_3 = *param_3 + 0x18;
        if ((*(ushort *)(param_5 + 2) < 0xb) || ((param_6 & 1) != 0)) {
          if (*(ushort *)(param_5 + 2) < 0xf) goto LAB_013d7ea0;
          goto LAB_013d7e94;
        }
LAB_013d7fc4:
        iVar12 = *param_3 + 8;
        *param_3 = iVar12;
        uVar18 = *(ushort *)(param_5 + 2);
      }
      else {
        if ((param_4 & 1) == 0) {
          *(undefined4 *)(param_1 + 0xf0) = *(undefined4 *)(param_2 + *param_3);
          iVar12 = *param_3;
          *param_3 = iVar12 + 4;
          *(undefined4 *)(param_1 + 0xf8) = *(undefined4 *)(param_2 + (iVar12 + 4));
          iVar12 = *param_3;
          *param_3 = iVar12 + 4;
          *(undefined4 *)(param_1 + 0xf4) = *(undefined4 *)(param_2 + (iVar12 + 4));
          iVar12 = *param_3;
          *param_3 = iVar12 + 4;
          *(undefined4 *)(param_1 + 0x104) = *(undefined4 *)(param_2 + (iVar12 + 4));
          iVar12 = *param_3;
          *param_3 = iVar12 + 4;
          *(undefined4 *)(param_1 + 0xfc) = *(undefined4 *)(param_2 + (iVar12 + 4));
          iVar12 = *param_3;
          *param_3 = iVar12 + 4;
          *(undefined4 *)(param_1 + 0x100) = *(undefined4 *)(param_2 + (iVar12 + 4));
        }
        else {
          *(undefined4 *)(param_2 + *param_3) = *(undefined4 *)(param_1 + 0xf0);
          iVar12 = *param_3;
          *param_3 = iVar12 + 4;
          *(undefined4 *)(param_2 + (iVar12 + 4)) = *(undefined4 *)(param_1 + 0xf8);
          iVar12 = *param_3;
          *param_3 = iVar12 + 4;
          *(undefined4 *)(param_2 + (iVar12 + 4)) = *(undefined4 *)(param_1 + 0xf4);
          iVar12 = *param_3;
          *param_3 = iVar12 + 4;
          *(undefined4 *)(param_2 + (iVar12 + 4)) = *(undefined4 *)(param_1 + 0x104);
          iVar12 = *param_3;
          *param_3 = iVar12 + 4;
          *(undefined4 *)(param_2 + (iVar12 + 4)) = *(undefined4 *)(param_1 + 0xfc);
          iVar12 = *param_3;
          *param_3 = iVar12 + 4;
          *(undefined4 *)(param_2 + (iVar12 + 4)) = *(undefined4 *)(param_1 + 0x100);
        }
        iVar12 = *param_3 + 4;
        *param_3 = iVar12;
        uVar18 = *(ushort *)(param_5 + 2);
        if ((10 < uVar18) && ((param_6 & 1) == 0)) {
          if (param_2 != 0) {
            if ((param_4 & 1) == 0) {
              *(undefined8 *)(param_1 + 0x130) = *(undefined8 *)(param_2 + iVar12);
            }
            else {
              *(undefined8 *)(param_2 + iVar12) = *(undefined8 *)(param_1 + 0x130);
            }
          }
          goto LAB_013d7fc4;
        }
      }
      if (uVar18 < 0xf) goto LAB_013d7ea0;
      if (param_2 != 0) {
        if ((param_4 & 1) == 0) {
          *(undefined4 *)(param_1 + 0x110) = *(undefined4 *)(param_2 + iVar12);
        }
        else {
          *(undefined4 *)(param_2 + iVar12) = *(undefined4 *)(param_1 + 0x110);
        }
      }
      goto LAB_013d7e94;
    }
    if ((((param_5 == 0) || (*(char *)(param_1 + 8) != '*')) || (*(ushort *)(param_5 + 2) < 0xb)) ||
       ((param_6 & 1) != 0)) goto LAB_013d7ea0;
    if (param_2 != 0) {
      if ((param_4 & 1) == 0) {
        *(undefined8 *)(param_1 + 0x130) = *(undefined8 *)(param_2 + *param_3);
      }
      else {
        *(undefined8 *)(param_2 + *param_3) = *(undefined8 *)(param_1 + 0x130);
      }
    }
    iVar12 = *param_3 + 8;
  }
  else {
    if (*piVar16 != 0x16b6) {
      if (param_2 != 0) {
        puVar3 = (undefined1 *)(param_2 + *param_3);
        puVar7 = (undefined1 *)(param_1 + 9);
        if ((param_4 & 1) == 0) {
          puVar3 = (undefined1 *)(param_1 + 9);
          puVar7 = (undefined1 *)(param_2 + *param_3);
        }
        *puVar3 = *puVar7;
      }
      *param_3 = *param_3 + 1;
    }
    if (param_2 == 0) {
      *param_3 = *param_3 + 0xc;
    }
    else if ((param_4 & 1) == 0) {
      *(undefined4 *)(param_1 + 0xe0) = *(undefined4 *)(param_2 + *param_3);
      iVar12 = *param_3;
      *param_3 = iVar12 + 4;
      *(undefined4 *)(param_1 + 0xe4) = *(undefined4 *)(param_2 + (iVar12 + 4));
      iVar12 = *param_3;
      *param_3 = iVar12 + 4;
      *(undefined4 *)(param_1 + 0xe8) = *(undefined4 *)(param_2 + (iVar12 + 4));
      iVar12 = *param_3;
      *param_3 = iVar12 + 4;
      *(undefined4 *)(param_1 + 0xec) = *(undefined4 *)(param_2 + (iVar12 + 4));
    }
    else {
      *(undefined4 *)(param_2 + *param_3) = *(undefined4 *)(param_1 + 0xe0);
      iVar12 = *param_3;
      *param_3 = iVar12 + 4;
      *(undefined4 *)(param_2 + (iVar12 + 4)) = *(undefined4 *)(param_1 + 0xe4);
      iVar12 = *param_3;
      *param_3 = iVar12 + 4;
      *(undefined4 *)(param_2 + (iVar12 + 4)) = *(undefined4 *)(param_1 + 0xe8);
      iVar12 = *param_3;
      *param_3 = iVar12 + 4;
      *(undefined4 *)(param_2 + (iVar12 + 4)) = *(undefined4 *)(param_1 + 0xec);
    }
LAB_013d7e94:
    iVar12 = *param_3 + 4;
  }
  *param_3 = iVar12;
LAB_013d7ea0:
  if (*(long *)(lVar6 + 0x28) == local_b0) {
    return;
  }
LAB_013d8324:
                    /* WARNING: Subroutine does not return */
  __stack_chk_fail();
}

```

## Findings from `FUN_013d5884`

- This is the extra-data dispatcher called by `FUN_013c117c` when tile flag bit `0x0001` is set.
- The extra type byte is stored at `param_1 + 8`; `param_3` is the shared byte cursor and `param_4 & 1` selects read/write direction.
- `param_7` is the tile pointer supplied by `FUN_013c117c`; `param_8` is the map version. Some branches also inspect the foreground item ID through the tile pointer and version-gate fields.
- Types above `0x52` trigger the `Bad type of %d detected in tileextra` log. The switch includes many distinct layouts, including variable-length strings and arrays, so a flat fixed-size extra payload cannot work.
- Helpers such as `FUN_018894c4`, `FUN_013d863c`, `FUN_013d866c`, and `FUN_013d86d4` perform repeated field serialization/deserialization. Their exact primitive widths should be confirmed by inspecting those helper functions.
## Comparison: Ghidra extra dispatcher vs `contoh.go`

### Explicit case IDs

- `FUN_013d5884` has explicit cases in these ranges: `1–4`, `6–16`, `18–45`, `47–64`, and `66–81`.
- `contoh.go` handles: `1–4`, `6–12`, `14–21`, `23–28`, `30–45`, `47–69`, `72–75`, `77`, and `79–81`.
- Ghidra has explicit cases absent from Go: **13, 22, 29, 64, 70, 71, 76, 78**.
- Go has no-payload cases 17 and 65. Ghidra has no explicit switch arm for them, consistent with no type-specific payload in the dispatcher default path.
- Ghidra's warning check logs values greater than `0x52`; type `0x52` itself has no explicit case in the pasted switch, so its behavior should be checked separately.

### Confirmed or likely layout differences

| Extra type | Ghidra evidence | `contoh.go` / Vortenix comparison |
|---:|---|---|
| 1 and 2 | Separate switch arms | Go comments label type 1 as Sign and type 2 as Door. Vortenix labels type 1 Door and type 2 Sign; this agrees with GrowDocs' type list. Go's names are reversed. |
| 6, 7, 12, 13 | Types 6, 7, 12, and 13 share three string reads followed by one byte. | Go has the matching three-string cases for 6, 7, and 12, but no type 13. Vortenix models the trailing field as `uint8_t`. |
| 9 | Reads the base field, then conditionally reads another value for foreground ID `0x14c6`, or `0x29a0` on world versions above 16. | Go's type 9 reads only its base `TimePassed` field. These item/version cases can leave the Go cursor behind. |
| 17 and 65 | No explicit switch arms. | Go labels both as no payload; likely equivalent, subject to verifying common post-switch handling. |

The ID comparison does not prove that all shared cases have identical field widths. Helper calls (`FUN_013d863c`, `FUN_013d866c`, `FUN_013d86d4`, `FUN_013d874c`, and `FUN_018894c4`) still need to be resolved before trusting every byte count in Go.