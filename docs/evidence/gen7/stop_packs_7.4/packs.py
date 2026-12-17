"""7.4 T20.c1 stop packs (C0053): one pack per at-stop row, INDEX.tsv beside them. Packs hold game bytes (D46): --out must
be under .run/ (refused elsewhere). Moved from .run/7.4/stop/ at 7.4 T22; ROWS and EXPERIMENTS are 7.4's round, edit
them for a new round. 8.4 T10.c1: ROWS is 8.4's round (docs/evidence/gen8/wall_classes_8.4.md probed + no-draft rows);
7.4's round stays as ROWS_74 / VAL_74 / EXPERIMENTS_74; 8.4 experiments come from the row's pool_notes `untried:` clause.

Per drafted row: copy the unit to <out>/work/<va>/, flip ONLY the row's own `#ifdef NON_MATCHING` (found by its
`// FUNCTION: USA 0x<VA>` marker), plus helper guards (no FUNCTION marker in the block or 3 lines above) only when the
copy fails to compile; msvc71.compile_one with build.flags_of(unit); `va_dis.py obj` beside retail; `va_dis.py dis`.
Census rows (no marker in src): retail dis, callees named from symbols.txt/symbols_pin.txt, callers by rel32 call scan.
Stop note: ledger attempts/best (match_one.load_ledger, is_attempt), guard comment lines, pointers, one untried
experiment (7.4: EXPERIMENTS_74 below, hand-written from the packs; 8.4: experiment()). No match_one runs. Scratch copies deleted at the end.
usage: packs.py --out .run/<phase>/stop [VA ...]   (run from the repo root or anywhere; the repo is found upward)
"""
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

REPO = next(d for d in Path(__file__).resolve().parents if (d / "tools" / "build.py").is_file())
sys.path.insert(0, str(REPO / "tools"))
import build  # noqa: E402
import match_one  # noqa: E402
import msvc71  # noqa: E402
import vv_inputs  # noqa: E402
import xbe_info  # noqa: E402

PY = sys.executable
SRC = REPO / "src"
OUT = WORK = None  # set by main from --out
GUARD = "#ifdef NON_MATCHING"

ROWS_74 = [  # (VA, short): 7.4's round
    ("001255DB", "RenderGameScene"), ("000DC46C", "Transition"), ("0006B425", "RenderLighting"),
    ("000D0973", "LightningFlashUpdate"), ("000D69DF", "GenerateEnvironmentMap"),
    ("000B3964", "GetFogShaderParameters"), ("000B67C1", "SwampSceneRenderScene"), ("000D0C95", "FogZoneRender"),
    ("000D8682", "DrawDome"), ("000E6546", "RenderControllerMessage"),
    ("000BA510", "PlaySound"), ("0010F4FB", "NotifyTarget"), ("0010F5BB", "ActivateTarget"),
    ("000D1A27", "FireFlyResourceCtor"), ("000DE0F6", "GetPlaneEquation"), ("000DE552", "TrimFrustum"),
    ("000DE1FC", "TransformPlane"), ("000B1F90", "CheckLineAgainstSphere"), ("000DF5B7", "PointInTriangle"),
    ("000DF873", "SphereHitTag"), ("00132414", "RoachFrameTick"), ("000F8041", "FallOfDoomFrameTick"),
    ("0010A0EA", "GetBlendedCamera"), ("00137D6F", "DebugCamUpdate"), ("0007FDA7", "GasPumpTimerEvent"),
    ("00081BCB", "RocketFrameTick"), ("0006D657", "FFlyEmitterStep"), ("00079EC5", "FlourSackLoad"),
    ("0002A7C6", "HannahFrameTick"),
]

# 7.4 round: docs/ops/validation/gen7.md pointers per row (7.3 forms F*, probes P*)
VAL_74 = {
    "001255DB": "V7.3-P3, P2, B4, K6, R6", "000DC46C": "V7.3-P4, B4, K6, R6", "0006B425": "V7.3-P5, P2, B4, K6, R6",
    "000D0973": "V7.3-P6, B4, K6, R6", "000D69DF": "V7.3-P7, P2, B4, K6, R6", "000B3964": "V7.3-P2, P12",
    "000B67C1": "V7.3-P2, P12", "000D0C95": "V7.3-P2, P12", "000D8682": "V7.3-P2, P12", "000E6546": "V7.3-P2, P12",
    "000BA510": "V7.3-P9, K10", "0010F4FB": "V7.3-P8, K11", "0010F5BB": "V7.3-P8, K11", "000D1A27": "V7.3-P8, K11",
    "000DE0F6": "V7.3-P10, F6, K7", "000DE552": "V7.3-F5", "000DE1FC": "V7.3-F5", "000B1F90": "V7.3-P11, K7",
    "000DF5B7": "V7.3-F6", "000DF873": "V7.3-F6", "00132414": "V7.3-F3, F7, K8", "000F8041": "V7.3-F5",
    "0010A0EA": "V7.3-F5", "00137D6F": "V7.3-F6", "0007FDA7": "V7.3-F6", "00081BCB": "V7.3-F6, K8",
    "0006D657": "V7.3-F6", "00079EC5": "(none in 7.3; T19.c3 stop notes: phase-ends/current/logs/T19.c3.md)",
    "0002A7C6": "(none in 7.3; T19.c4 stop notes: phase-ends/current/logs/T19.c4.md)",
}

EXPERIMENTS_74 = {}  # VA -> one untried experiment (7.4 round, filled from the packs; see the bottom of this file)

ROWS = [  # (VA, short): 8.4 T10 round, wall_classes_8.4.md probed + no-draft rows
    ("00133F82", "WhammyProjectileMain_FrameTick"),
    ("000DE0F6", "GetPlaneEquation"),
    ("000C5257", "ZoneNode_Init"),
    ("000C54D0", "Swamp_LoadWorld"),
    ("000C9AE6", "RegionTrigger_Save"),
    ("000CA08B", "RegionManager_Create"),
    ("000DF873", "BSPnode_SphereHitTag"),
    ("000DF5B7", "BSPnode_PointInTriangle"),
    ("0010A0EA", "CameraManager_GetBlendedCamera"),
    ("0006F61F", "FFlyRingSurf_Spawn"),
    ("0006F7B1", "FFlyPlaneSurf_Spawn"),
    ("0006D657", "FFlyEmitter_Step"),
    ("000DD4A5", "Matrix_AffineMultiply"),
    ("000DDD76", "Matrix_Orient"),
    ("000DE1FC", "TransformPlane"),
    ("000DE552", "Frustum_TrimFrustum"),
    ("0004AE71", "KosmoBotHeadMain_AnimationTrigger"),
    ("000B032F", "GatorNode_UpdateDeformationMatrices"),
    ("0013DD41", "ChaptersMenu_UpdatePic"),
    ("000573CD", "AirplaneCam_GetViewMatrix"),
    ("001138D0", "MusicManager_PopOverlay"),
    ("000BD9A2", "ResourceCache_ResourceCache"),
    ("00137D6F", "DebugCam_Update"),
    ("000B8EDE", "SwampSound_GetWaveData"),
    ("000BA510", "SoundManager_PlaySound"),
    ("000DDC1E", "Matrix_View"),
    ("00034FE2", "BeepTDF_ParseRawData"),
    ("000CD9FE", "LightManager_GetLights"),
    ("0002E831", "FanBoatWake_Update"),
    ("0007FDA7", "GasPumpMain_TimerEvent"),
    ("000D1A27", "FireFlyResource_FireFlyResource"),
    ("0008F1E9", "DollyMain_SetState"),
    ("0010EB1A", "CarriedObjectMain_Message"),
    ("000ED7EA", "Critter_CanJorgeCollideWithMe"),
    ("0013F331", "VoodooShopVinceMain_AnimationFinished"),
    ("00061379", "VinceGatekeeperJam_Setup"),
    ("000614F6", "VinceGatekeeperJam_SetState"),
    ("0007DE6D", "CymbalsMain_FrameTick"),
    ("000DF42A", "Bog_SortGeometry"),
    ("00132414", "RoachMain_FrameTick"),
    ("000ED493", "CritterMain_CollidedWith"),
    ("000EEACE", "Critter_Load"),
    ("000F3C8C", "MonsterGiblets_Giblet_Update"),
    ("0006AD77", "SpotLightBeam_SpotLightBeam"),
    ("0006E30A", "FFlyLinearCurveCtrlV3_Evaluate"),
    ("000D1C32", "RumbleResource_GenSamples"),
    ("000A0470", "BoxGateHintRegionMain_EnteringRegion"),
    ("0009CBA1", "LeverTNTMain_Message"),
    ("000D64A2", "SwampSpookyRenderer_FinishRender"),
    ("000ED200", "Critter_GetAngleDiff"),
    ("000E6A70", "SkullUIMain_Message"),
    ("0006E12D", "FFlyLinearCurveCtrl_Evaluate"),
    ("000AF59D", "GatorNode_Update"),
    ("00064515", "RodeoRatMain_RodeoRatMain"),
    ("0006A615", "LanternMain_LanternMain"),
    ("0002A7C6", "HannahMain_FrameTick"),
    ("00079EC5", "FlourSackMain_Load"),
    ("00136A17", "EyeCam_LosingControl"),
    ("0002A9F6", "HannahMain_TimerEvent"),
    ("000C7BC4", "ParticleRenderer_Render"),
    ("000406CC", "CarRideMain_Message"),
    ("000408A9", "CarRideMain_AnimationTrigger"),
    ("00029B3D", "WindyBits_Render"),
    ("000BD419", "ModelResource_ModelResource"),
    ("0003BA7A", "WheelOfMysteryMain_FrameTick"),
    ("00125854", "VinceLoadScreen_RenderLoadScene"),
]

# gen8 evidence pointers per row ("-" = none; pool_notes lines found by grep at run time)
VAL = {
    "00133F82": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000DE0F6": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000C5257": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000C54D0": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000C9AE6": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000CA08B": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000DF873": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000DF5B7": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "0010A0EA": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "0006F61F": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "0006F7B1": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "0006D657": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000DD4A5": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000DDD76": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000DE1FC": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000DE552": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "0004AE71": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000B032F": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "0013DD41": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000573CD": "gen8: census_8.2_keys.md, census_8.3_keys.md, slot_pins_8.2.md, slot_pins_8.2_rows.md",
    "001138D0": "gen8: census_8.2_keys.md, census_8.3_keys.md, merged_tails_8.4.md",
    "000BD9A2": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "00137D6F": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000B8EDE": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000BA510": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000DDC1E": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "00034FE2": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000CD9FE": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "0002E831": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "0007FDA7": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000D1A27": "gen8: census_8.2_keys.md, census_8.3_keys.md, merged_tails_8.4.md",
    "0008F1E9": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "0010EB1A": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000ED7EA": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "0013F331": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "00061379": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000614F6": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "0007DE6D": "gen8: census_8.2_keys.md, census_8.3_keys.md, slot_pins_8.2.md, slot_pins_8.2_rows.md",
    "000DF42A": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "00132414": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000ED493": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000EEACE": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000F3C8C": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "0006AD77": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "0006E30A": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000D1C32": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000A0470": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "0009CBA1": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000D64A2": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000ED200": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000E6A70": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "0006E12D": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "000AF59D": "gen8: census_8.2_keys.md, census_8.3_keys.md",
    "00064515": "-",
    "0006A615": "-",
    "0002A7C6": "gen8: census_8.2_keys.md, census_8.3_keys.md, slot_pins_8.2_rows.md, slot_pins_8.2_rows.tsv",
    "00079EC5": "gen8: census_8.2_keys.md, census_8.3_keys.md, slot_pins_8.2_rows.md, slot_pins_8.2_rows.tsv",
    "00136A17": "gen8: census_8.2_keys.md, census_8.3_keys.md, slot_pins_8.2_rows.md, slot_pins_8.2_rows.tsv",
    "0002A9F6": "gen8: census_8.3_keys.md, packet_8.3/literals.md, packet_8.3/statics.md",
    "000C7BC4": "gen8: census_8.3_keys.md, packet_8.3/name_form.md, packet_8.3/statics.md",
    "000406CC": "gen8: census_8.3_keys.md, packet_8.3/statics.md",
    "000408A9": "-",
    "00029B3D": "gen8: census_8.3_keys.md, packet_8.3/name_form.md, packet_8.3/statics.md",
    "000BD419": "gen8: census_8.2_keys.md, packet_8.3/hand_pins.md",
    "0003BA7A": "gen8: census_8.3_keys.md, packet_8.3/statics.md",
    "00125854": "gen8: census_8.3_keys.md, packet_8.3/statics.md",
}


def experiment(va):
    """8.4 round: the row's pool_notes `untried:` clause when it names one, else none recorded."""
    p = REPO / "config/pool_notes.toml"
    for ln in p.read_text(encoding="utf-8").splitlines():
        if f"0x{va}".lower() in ln.lower() or (SYMS.get(int(va, 16)) and ln.startswith(f'"{SYMS[int(va, 16)][0]}"')):
            u = re.findall(r"untried: ([^;·\"]*)", ln)
            if u and not u[-1].strip().startswith("none"):
                return u[-1].strip()
    return "none recorded (8.4 T10)"


SYMS = {}

JMP = re.compile(r"^(j\w+|call|loop\w*)$")


def syms():
    m = {}
    for p in (REPO / "config/retail/symbols.txt", REPO / "config/retail/symbols_pin.txt"):
        for ln in p.read_text(encoding="utf-8").splitlines():
            t = ln.split()
            if len(t) >= 4 and t[0].startswith("0x") and t[1] == "func":
                m.setdefault(int(t[0], 16), (t[3], int(t[2], 16) if t[2] != "-" else None, p.name))
    return m


def find_marker(va):
    pat = re.compile(rf"//\s*FUNCTION:\s*USA\s+0x{va}\b", re.I)
    hits = []
    for p in SRC.rglob("*"):
        if p.suffix.lower() in (".cpp", ".c", ".h", ".inl") and p.is_file():
            t = p.read_text(encoding="utf-8", errors="replace")
            if pat.search(t):
                hits.append(p)
    return hits, pat


def guard_spans(lines):
    """[(start, end)] of `#ifdef NON_MATCHING` blocks (depth-matched #endif)."""
    out = []
    for i, l in enumerate(lines):
        if l.strip() == GUARD:
            d = 0
            for j in range(i, len(lines)):
                s = lines[j].strip()
                if s.startswith("#if"):
                    d += 1
                elif s.startswith("#endif"):
                    d -= 1
                    if d == 0:
                        out.append((i, j))
                        break
    return out


def run(cmd):
    r = subprocess.run(cmd, capture_output=True, text=True, errors="replace")
    return r.returncode, r.stdout + r.stderr


def norm(t, wild=False):
    """Instruction text for a real-diff test: jump/call targets, absolute addresses and (on a relocated line,
    wild) every number are wildcards, as va_dis obj compares a relocated field by target."""
    wild = wild or ";" in t
    t = t.split(";")[0].strip()
    t = re.sub(r"\[(0|0x[0-9a-f]+)\]", "[A]", re.sub(r"0x[0-9a-f]{4,}", "A", t))
    if wild:
        t = re.sub(r"\b(0x[0-9a-f]+|\d+)\b", "A", t)
    m = t.split(" ", 1)
    if JMP.match(m[0]):
        return m[0] + " T"
    return t


def first_real(objout):
    """-> (`>>` line, first real diff line or None, displaced?)."""
    rows = [l for l in objout.splitlines() if l[:2] in (">>", "  ") and " | " in l]
    k0 = next((i for i, l in enumerate(rows) if l.startswith(">>")), None)
    if k0 is None:
        return None, None, False

    def sides(l):
        a, b = l[3:].split(" | ", 1)
        a, b = a.split(None, 2), b.split(None, 2)
        return (a[2] if len(a) > 2 else ""), (b[2] if len(b) > 2 else "")
    o, r = sides(rows[k0])
    ot, rt = o.split(" ")[0] if o else "", r.split(" ")[0] if r else ""
    displaced = bool(o and r and JMP.match(ot) and ot == rt and norm(o) == norm(r, ";" in o))
    if displaced:  # displaced only when the target moved by no more than the functions' size difference (C0053)
        m = re.search(r"\((\d+) B.*retail 0x([0-9A-F]+) \((\d+) B\)", objout)
        to, tr = re.search(r"0x([0-9a-f]+)$", o.split(";")[0].strip()), re.search(r"0x([0-9a-f]+)$", r)
        if m and to and tr:
            delta = int(to.group(1), 16) - (int(tr.group(1), 16) - int(m.group(2), 16))
            displaced = abs(delta) <= abs(int(m.group(1)) - int(m.group(3)))
    if not displaced:
        return rows[k0], None, False
    for l in rows[k0 + 1:]:
        o, r = sides(l)
        if norm(o) != norm(r, ";" in o):
            return rows[k0], l, True
    return rows[k0], None, True


def callers(va, xd, x, S):
    """Functions holding a rel32 call (E8) to va, named from the symbol tables; and the count of dword refs."""
    hits, drefs = set(), 0
    tgt = struct.pack("<I", va)
    starts = sorted(S)
    import bisect
    for sec in x.get("sections", []):
        vaddr, o = sec["virtualAddr"], sec["rawAddr"]
        buf = xd[o:o + sec["rawSize"]]
        for mm in re.finditer(b"\xe8", buf):
            i = mm.start()
            if i + 5 <= len(buf) and (vaddr + i + 5 + struct.unpack_from("<i", buf, i + 1)[0]) & 0xFFFFFFFF == va:
                k = bisect.bisect_right(starts, vaddr + i) - 1
                if k >= 0 and vaddr + i < starts[k] + (S[starts[k]][1] or 1):
                    hits.add(f"{S[starts[k]][0]} 0x{starts[k]:08X}")
                else:
                    hits.add(f"? (call at 0x{vaddr + i:08X})")
        drefs += buf.count(tgt)
    return sorted(hits), drefs


def ledger(sym_name, va):
    rows = [r for r in match_one.load_ledger() if (r.get("symbol") == sym_name or
            (r.get("va") or "").lower() == f"0x{va}".lower()) and match_one.is_attempt(r)]
    best = max(rows, key=lambda r: (r.get("rc") == 0, r.get("objdiff") or 0), default=None)
    btxt = "-" if best is None else f"{best.get('objdiff')} bytes {best.get('bytes')} ({best.get('phase')} {best.get('task')})"
    phases = sorted({r.get("phase") for r in rows}, key=lambda p: tuple(int(x) for x in str(p).split(".")))
    return len(rows), btxt, phases


def pool_lines(va):
    p = REPO / "config/pool_notes.toml"
    return [f"config/pool_notes.toml:{i}" for i, l in enumerate(p.read_text(encoding="utf-8").splitlines(), 1)
            if f"0x{va}".lower() in l.lower()]


def build_draft(va, src, pat, sym_name, wd):
    raw = src.read_bytes().decode("utf-8")
    crlf = "\r\n" in raw
    lines = raw.replace("\r\n", "\n").split("\n")
    mk = next(i for i, l in enumerate(lines) if pat.search(l))
    spans = guard_spans(lines)
    own = None  # the first `#ifdef NON_MATCHING` after the marker with only comments/blank lines between
    for k in range(mk + 1, len(lines)):
        s = lines[k].strip()
        if s == GUARD:
            own = next(((a, b) for a, b in spans if a == k), None)
            break
        if s and not s.startswith("//"):
            break
    info = {"marker": mk + 1, "own": None, "helpers": [], "comments": [], "fail": None}
    if own is None:
        info["fail"] = "no own `#ifdef NON_MATCHING` after the marker's comment lines"
        return None, info
    info["own"] = own[0] + 1
    info["comments"] = [l for l in lines[mk + 1:own[0]]  # notes between the marker and the guard (not annotations)
                        if l.strip().startswith("//") and not re.match(r"\s*//\s*(PROTOTYPE|NAME):", l)]
    for l in lines[own[0] + 1:own[1]]:  # the contiguous comment lines that open the guard
        if not l.strip().startswith("//"):
            break
        info["comments"].append(l)
    rel = src.relative_to(SRC).as_posix().lower()
    units = build.unit_map(build.UNITS).get(rel, [])
    if len(units) != 1:
        info["fail"] = f"{len(units)} units map to {rel}"
        return None, info
    info["opt"] = units[0].get("opt")
    flags = [f"/I{src.parent}"] + build.flags_of(units[0]) + build.src_include(SRC)
    bindir = vv_inputs.load_config().get("msvc71_dir")
    wd.mkdir(parents=True, exist_ok=True)
    copy, obj = wd / src.name, wd / (src.stem + ".obj")

    def compile_with(flip, fix=False):
        ls = list(lines)
        for s in flip:
            ls[s] = "#if 1"
        if fix:  # C2552 only: `Vector3 x = {a, b, c};` -> `Vector3 x(a, b, c);` inside the row's own block
            for k in range(own[0], own[1]):
                ls[k] = re.sub(r"\bVector3 (\w+) = \{(.*)\};", r"Vector3 \1(\2);", ls[k])
        txt = "\n".join(ls)
        copy.write_bytes((txt.replace("\n", "\r\n") if crlf else txt).encode("utf-8"))
        if obj.exists():
            obj.unlink()
        return msvc71.compile_one(bindir, copy, flags, obj, scratch=wd)
    ok, codes, text = compile_with([own[0]])
    if not ok:
        def has_marker(s, e):
            return any("FUNCTION:" in l for l in lines[max(0, s - 3):e + 1])
        helpers = [s for s, e in spans if s != own[0] and not has_marker(s, e)]
        ok, codes, text = compile_with([own[0]] + helpers)
        info["helpers"] = [f"{src.name}:{s + 1} (next: {lines[s + 1].strip()[:60]})" for s in helpers]
        info["first_fail"] = " ".join(codes)
        if not ok and "C2552" in codes:
            ok, codes, text = compile_with([own[0]] + helpers, fix=True)
            info["fix"] = ("scratch-only fix for C2552 (tracked draft does not compile): own block's "
                           "`Vector3 x = {a, b, c};` aggregate inits rewritten `Vector3 x(a, b, c);`")
        if not ok:
            info["fail"] = f"compile failed {codes}: {text[:300]}"
            return None, info
    return obj, info


def pack(va, short, S, xd, x):
    vai = int(va, 16)
    name, rsize, symsrc = S.get(vai, (None, None, None))
    hits, pat = find_marker(va)
    out = OUT / f"{va}_{short}.txt"
    n, best, phases = ledger(name, va)
    H = [f"# {va} {short}", f"VA 0x{va}  symbol {name}  (from {symsrc})", f"retail size {rsize and hex(rsize)}"]
    body, info, rc_obj, ffirst, freal, disp = [], {}, None, None, None, False
    unit = "-"
    if hits:
        src = hits[0]
        unit = src.relative_to(REPO).as_posix()
        obj, info = build_draft(va, src, pat, name, WORK / va)
        H.append(f"unit {unit}  opt {info.get('opt')}  marker line {info.get('marker')}  own guard line {info.get('own')}")
        if len(hits) > 1:
            H.append(f"NOTE marker in {len(hits)} files: {[h.relative_to(REPO).as_posix() for h in hits]}")
        H.append("helper guards flipped: " + ("; ".join(info["helpers"]) if info.get("helpers") else "none")
                 + (f"  (own-only compile failed: {info['first_fail']})" if info.get("first_fail") else ""))
        if info.get("fix"):
            H.append(info["fix"])
        if obj is not None:
            rc_obj, o = run([PY, str(REPO / "tools/va_dis.py"), "obj", str(obj), name, va])
            body += ["", "## va_dis obj (our draft | retail)", o.rstrip()]
            ffirst, freal, disp = first_real(o)
        else:
            body += ["", f"## draft: NOT BUILT: {info.get('fail')}"]
    else:
        H.append("unit - (census row: no FUNCTION marker in src)  no draft")
    rc_d, d = run([PY, str(REPO / "tools/va_dis.py"), "dis", va, str(rsize or 0x100)])
    body += ["", f"## va_dis dis {va} {hex(rsize or 0x100)}", d.rstrip()]
    if not hits:
        callees = []
        for l in d.splitlines():
            m = re.search(r"\b(call|jmp)\s+0x([0-9a-f]+)$", l)
            if m:
                t = int(m.group(2), 16)
                if t in S and t != vai:
                    callees.append(f"{S[t][0]} 0x{t:08X}")
                elif m.group(1) == "call":
                    callees.append(f"? 0x{t:08X}")
        cl, dr = callers(vai, xd, x, S)
        body += ["", "## census: no draft", "callees (va_dis dis targets named from symbols.txt/symbols_pin.txt): "
                 + (", ".join(dict.fromkeys(callees)) or "none"),
                 "callers (rel32 call scan of the retail image): " + (", ".join(cl) or "none (virtual or data-only)"),
                 f"dword refs to the VA in the image (vtable slots, pointers): {dr}"]
    diff = ["", "## first difference"]
    if hits and rc_obj is not None:
        if rc_obj == 0:
            diff.append("BYTE-EQUAL NOW: va_dis obj rc 0 (draft matches; not finished here)")
        else:
            diff.append(ffirst or "(no `>>` line)")
            if disp:
                diff.append(f"`>>` is a displaced jump only (C0053); first real diff: {freal}")
    elif hits:
        diff.append("no draft built")
    else:
        diff.append("census row: no draft")
    note = ["", "## stop note",
            f"ledger (all phases, is_attempt): {n} attempts, best {best}, phases {', '.join(map(str, phases)) or '-'}",
            "guard comment lines (verbatim):"] + [f"    {c}" for c in info.get("comments", [])] + [
            f"evidence: {VAL.get(va, '-')} (7.4 round lines: docs/ops/validation/gen7.md)",
            "pool_notes: " + (", ".join(pool_lines(va)) or "none"),
            "untried experiment (not in the ledger forms, guard notes, validation lines or pool_notes; legal under "
            "CONVENTIONS.md §4 forbidden list, D116, D117/D157, and §5 NON_MATCHING):",
            "    " + experiment(va)]
    out.write_text("\n".join(H + diff + note + body) + "\n", encoding="utf-8")
    off = "-"
    src_line = freal if disp and freal else ffirst
    if src_line:
        m = re.match(r"^..\s+([0-9A-F]{4})\s", src_line)
        off = f"+0x{m.group(1)}" if m else "(ours lacks the line)"
    eq = "BYTE-EQUAL" if rc_obj == 0 else ("no-draft" if not hits else ("build-failed" if rc_obj is None else ""))
    return [va, name or "-", unit, str(n), best, off + (" (real; >> displaced)" if disp else ""),
            out.relative_to(REPO).as_posix(), eq], info


def main(argv):
    global OUT, WORK
    if len(argv) < 2 or argv[0] != "--out":
        print("usage: packs.py --out .run/<phase>/stop [VA ...]"); return 2
    OUT = Path(argv[1]).resolve()
    if not OUT.is_relative_to(REPO / ".run"):
        print(f"refused: --out {OUT} is not under {REPO / '.run'} (packs hold game bytes, D46)"); return 2
    WORK = OUT / "work"
    argv = argv[2:]
    OUT.mkdir(parents=True, exist_ok=True)
    S = syms()
    SYMS.update(S)
    xd = vv_inputs.input_path("retail_xbe").read_bytes()
    x = xbe_info.parse_xbe(xd)
    want = {a.upper() for a in argv}
    rows = [r for r in ROWS if not want or r[0] in want]
    idx = ["va\tsymbol\tunit\tledger_attempts\tbest\tfirst_diff\tpack\tflag"]
    fails = 0
    for i, (va, short) in enumerate(rows, 1):
        row, info = pack(va, short, S, xd, x)
        idx.append("\t".join(row))
        if info.get("fail"):
            fails += 1
        print(f"PROGRESS: rows {i}/{len(rows)}  {va} {short} {row[5]} {row[7]} {info.get('fail') or ''}"[:200])
    if not want:
        (OUT / "INDEX.tsv").write_text("\n".join(idx) + "\n", encoding="utf-8")
    shutil.rmtree(WORK, ignore_errors=True)
    print(f"packs {len(rows)}, draft failures {fails}")
    return 1 if fails else 0


# One untried experiment per row (T20.c1, read from each pack's diff and guard notes; checked against the guard comment
# lines, pool_notes and validation.md V7.3 lines named in the pack, which are the only form records: ledger rows carry
# no form text). Every one is legal under CONVENTIONS.md §4 (no volatile, attribute, pragma, asm, global trick,
# __forceinline or new helper; stand-ins neutral and `!FAKE`-marked) and §5 (stays under NON_MATCHING until 100 + bytes).
_CENSUS = ("no draft: write a plain first draft from the prototype function (PREVIEW twin) under NON_MATCHING, then "
           "probe whether its no-gap g_swamp reload (V7.3-P2) survives in our build before any form work; no lever "
           "has been tried on this row")
EXPERIMENTS_74.update({
    "001255DB": "drop the `Swamp* v0` stand-in and bind `SwampScene& v1 = g_swamp->GetScene();` as the FIRST "
                "statement inside `if (g_swamp->GetCamera())`, using v1 for both UpdateScene and RenderScene "
                "(scene ref bound inside the test block, before g_CameraManager->Update; notes list a scene ref, not "
                "its placement or the shared use)",
    "000DC46C": "keep `renderer` declared after the input lines but bind it through a pointer stand-in "
                "`SwampRenderer* v2 = &g_swamp->GetRenderer();` placed BEFORE `SwampInput* p` (pointer, not "
                "reference, first; notes tried the reference declared first and after, not a pointer)",
    "0006B425": "drop the `p` stand-in: write `g_swamp->GetRenderer().SetTexture(0, "
                "g_swamp->GetTextureManager().GetDefaultTexture());` as one call, then bind `SwampRenderer& v1 = "
                "g_swamp->GetRenderer();` AFTER it for the later uses (renderer as the call's object first)",
    "000D0973": "split the two size reads into one `SwampRenderer& v4 = g_swamp->GetRenderer();` bound AFTER the "
                "v1/v2 x87 statements (just before `_halfWidth`), keeping v0 as the input read; notes list renderer "
                "ref/pointer locals but not one bound after the float stand-ins",
    "000D69DF": "evaluate CreateCubemap through a pointer stand-in to the texture manager bound before the renderer: "
                "`TextureManager* v3 = &g_swamp->GetTextureManager();` above `SwampRenderer& v1`, then "
                "`v3->CreateCubemap(size, D3DFMT_R5G6B5)`",
    "000B3964": _CENSUS, "000B67C1": _CENSUS, "000D0C95": _CENSUS, "000D8682": _CENSUS, "000E6546": _CENSUS,
    "000BA510": "test the handle with the header's `sh.IsValid()` instead of the raw `sh._Resource` in the `||` "
                "(SwampResource.h:43, PDB member; the test is a call expression on the address-taken handle)",
    "0010F4FB": "replace the iterator loop with an index loop `for (unsigned int i = 0; i < targets.size(); i++) "
                "targets[i]->GetScript()->Message(this, message, 0);` (P8 and notes tried loop kinds and returns, "
                "not the index form, which changes the blocks the _Tidy tail joins)",
    "0010F5BB": "same as NotifyTarget: index loop `for (unsigned int i = 0; i < targets.size(); i++) "
                "targets[i]->GetScript()->Activate();` in place of the iterator loop",
    "000D1A27": "write the header check as one conditional assignment `_bin = (_bin->id != 0x594C4646 || "
                "_bin->version != 3 || _bin->dataSize != 0x14C) ? 0 : _bin;` inside `if (_bin)`, then the "
                "existing `if (_bin) _valid = true;` (a ?: store, not an if/else chain; P8 and notes list if/else, "
                "else-if and nested forms only)",
    "000DE0F6": "commute only the first product of the cross y term: `v1.x * v2.z - v2.x * v1.z` in place of "
                "`v2.z * v1.x - v2.x * v1.z` (the +0x4F `fld mem` vs `fld st(1)`; notes tried dot term order and "
                "const-ref/named v1, v2, not product operand order in the cross)",
    "000DE552": "drop the named `v5`/`projPt` locals: write v6 as `Vector3 v6(pts[v1].x - v3.x * v4 - camPos.x, ...)` "
                "(same evaluation order), so rotVec.x's first product reads a different v6 temp lifetime (notes: "
                "inlined v6/v7 tried, inlined projPt not)",
    "000DE1FC": "carry the Apply difference out by value: declare `Vector3 v2;` before the Apply block, set "
                "`v2 = Vector3(normalPt1.x - planePt1.x, ...)` inside it with normalPt1 block-scoped, then "
                "`normal1 = Normalize(v2)` after (retail shares normalPt1's slot with normal1; notes tried carrying "
                "it by pointer only)",
    "000B1F90": "C0054 double stand-in: `double v2 = rcpLen;` and use v2 in all three normLineDir products (keeps "
                "rcpLen on x87 to its last use, retail pops it later; notes tried const float& aliases only)",
    "000DF5B7": "move `spokes[2] = Vector3(v2.x - pt.x, ...)` from the top to the first line after the first "
                "block's return test (pt/v2 pointers then live into the second block, moving the early `pop esi`; "
                "notes and P3 tried only compare forms)",
    "000DF873": "declare `SphereHitResult result;` after the startY line (keep the `result.pct` and `result.tag` "
                "stores where they are), so its first reference follows startY's in cl's slot order (retail result "
                "0x50, ours 0x4c; notes name address-taken order, not this placement)",
    "00132414": "named by-value copies of both positions: `Vector3 v1 = v0->GetWorldPosition(); Vector3 v2 = "
                "_node->GetWorldPosition();` then `Vector3 tovince(v1.x - v2.x, ...)` (three Vector3 slots = "
                "retail's 0x30 frame; 6.4 T11.c4 tried pointer, const-ref, comma, componentwise, function-scope "
                "forms; V7.3-F3 operator forms, not named copies)",
    "000F8041": "C0054 double stand-in: `double v4 = 1.0f - result1->_pct;` in the `newloc -= delta * s` block "
                "(retail keeps s on x87: fld [delta.y]; fmul st(2); notes tried operand order, refs, scope)",
    "0010A0EA": "split temp's copy-init into a declaration and an assignment: `Vector3 temp; temp = *v1;` in the "
                "second block (the +0x106 vtable load retail schedules before the movsd copy)",
    "00137D6F": "move `Vector2 turn = pad->GetRightStick();` out of its block to before `Quaternion qh;` (turn is "
                "0x70 in retail above the Set temps 0x60; ours 0x64 below 0x6c)",
    "0007FDA7": "bind the normalized vector by reference instead of the pointer stand-in: `const Vector3& v2 = "
                "Normalize(diff);` with `v2.x * 1.5f` etc. in v3 (E3 aliases, float copies, by-value v3 and split "
                "sums tried; the reference-bound Normalize result not)",
    "00081BCB": "first repair the tracked draft (C2552: `Vector3 x = {..}` -> `Vector3 x(..)`, as this pack's "
                "scratch build), then reverse v5's dot term order to `tovince.x * flamedir.x + tovince.y * "
                "flamedir.y + tovince.z * flamedir.z` (the +0x111 diff is v5's term order on the repaired draft)",
    "0006D657": "hoist `int hi = 0;` from the inner block to function scope as the first statement (before "
                "`if (!_pool)`), so a named zero competes with cl's cached zero for edi (retail's zero in esi dies "
                "after the rotation block; C0227 notes name the cached zero, not this hoist)",
    "00079EC5": "per-component copy then add in the inner block: `pos.x = l.x; pos.y = l.y; pos.z = l.z; pos.y += "
                "0.1f;` with `const Vector3& l = GetCritter()->GetLocation();` (y stays on x87 while z is copied; "
                "T19.c3 tried x,z,y order, copy+= of the whole Vector3, copy-then-y, ptr and const-ref locals)",
    "0002A7C6": "replace the IDLE use of the D157 `operator-` with a z-first hand form into diff (`diff.z = a.z - "
                "b.z; diff.x = a.x - b.x; diff.y = a.y - b.y;` under `// !FAKE: inliner; ...` and `// Stands in "
                "for:`), the guard's named need; T19.c4 hand-formed only the scalings",
})


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
