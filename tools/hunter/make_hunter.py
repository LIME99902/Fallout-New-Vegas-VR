"""Builds 'FNVVRMC - Hunter.esp': Hunter, the ripperdoc at the New Vegas Medical Clinic."""
import sys, struct, pickle, re
sys.path.insert(0, '/home/claude/hunter')
from tes import *

UP = '/mnt/user-data/uploads/Downloads/fnvvrmc_hunter/'
OUT = sys.argv[1] if len(sys.argv) > 1 else '/home/claude/hunter/out/FNVVRMC - Hunter.esp'

# ---------------------------------------------------------------- sources
small = pickle.load(open('/home/claude/hunter/data/fnv_small.pkl', 'rb'))
cells = pickle.load(open('/home/claude/hunter/data/fnv_cells.pkl', 'rb'))
_, lr = read_plugin(UP + 'LonesomeRoad.esm', want={'ARMO', 'DIAL'})
_, kr = read_plugin(UP + 'Kriss.esp')
FNV = {r.edid(): r for r in walk(small) if r.edid()}
LR = {r.edid(): r for r in walk(lr) if r.edid()}
KR = {r.edid(): r for r in walk(kr) if r.edid()}
cell = [r for r in walk(cells) if r.typ == 'CELL' and r.fid == 0xED19F][0]

# masters: 00 FalloutNV.esm, 01 LonesomeRoad.esm, 02 Kriss.esp ; our own forms 03xxxxxx
nid = [0x06000800]   # (6 masters: our own forms are 06xxxxxx; the low part - what saves keep - stays the same)
def new(): nid[0] += 1; return nid[0] - 1
def fid(v): return struct.pack('<I', v)

recs = {}   # top-level group label -> list of items

# ---------------------------------------------------------------- global the DLL watches
GLOB_ID = new()
glob = Rec('GLOB', GLOB_ID, subs=[['EDID', z('FNVVRMCHunterChrome')], ['FNAM', b's'], ['FLTV', f32(0.0)]])

# ---------------------------------------------------------------- black elite riot gear
def strip_hashes(r): r.subs = [s for s in r.subs if s[0] not in ('MODT', 'MO2T', 'MO3T', 'MO4T')]
ARM_ID, HLM_ID = new(), new()
arm = LR['NVDLC04ArmorRiotGearUnique'].copy(); arm.fid = ARM_ID; strip_hashes(arm)
arm.set('EDID', z('FNVVRMCHunterRiotGear')); arm.set('FULL', z("Hunter's Riot Gear"))
arm.set('MODL', z('NVDLC04\\Armor\\NVDLC04RiotGearArmor\\NVDLC04RiotGearArmorOutfitH.nif'))
arm.set('MOD2', z('NVDLC04\\Armor\\NVDLC04RiotGearArmor\\NVDLC04RiotGearArmorOutfit_H_GO.nif'))
arm.set('MOD3', z('NVDLC04\\Armor\\NVDLC04RiotGearArmor\\NVDLC04RiotGearArmorOutfitH_F.nif'))
hlm = LR['NVDLC04HelmetRiotGearUnique'].copy(); hlm.fid = HLM_ID; strip_hashes(hlm)
hlm.set('EDID', z('FNVVRMCHunterRiotHelmet')); hlm.set('FULL', z("Hunter's Riot Gear Helmet"))
hlm.set('MODL', z('NVDLC04\\Armor\\NVDLC04RiotGearArmor\\NVDLC04RiotGearArmorHelmetH.nif'))
hlm.set('MOD2', z('NVDLC04\\Armor\\NVDLC04RiotGearArmor\\NVDLC04RiotGearArmorHelmetH_GO.nif'))
for r in (arm, hlm): r.subs = [s for s in r.subs if s[0] not in ('MOD3', 'MOD4') or r is arm and s[0] == 'MOD3']

# (2.13.3) both pieces: +20 critical chance and 2 HP a second each, and light armor
def light_and_enchanted(r, ench_id):
    b = bytearray(r.get('BMDT')); b[4] &= ~(0x08 | 0x80) & 0xFF; r.set('BMDT', bytes(b))   # (general flags: 0x08 medium, 0x80 heavy)
    i_ = [k for k, x in enumerate(r.subs) if x[0] == 'FULL'][0] + 1
    r.subs = [x for x in r.subs if x[0] != 'EITM']
    r.subs.insert(i_, ['EITM', fid(ench_id)])
# ---------------------------------------------------------------- white/black Vector
VEC_ID = new()
vec = KR['WeapKrissCamo'].copy(); vec.fid = VEC_ID; strip_hashes(vec)
vec.subs = [s for s in vec.subs if not s[0].startswith('MO') or s[0] in ('MODL', 'MOD2')]
for s in vec.subs:   # Kriss.esp's own forms are 01xxxxxx inside it, 02xxxxxx here
    if len(s[1]) == 4 and s[0] not in ('DATA',) and s[1][3] == 0x01: s[1] = s[1][:3] + b'\x02'
vec.set('EDID', z('FNVVRMCHunterVector')); vec.set('FULL', z("Hunter's Vector"))
vec.set('MODL', z('weapons\\Kriss\\Kriss_hunter.nif'))
for i, n in ((1, 'acc'), (2, 'holo'), (3, 'acc_holo'), (4, 'supp'), (5, 'acc_supp'), (6, 'holo_supp'), (7, 'full')):
    vec.set('MWD%d' % i, z('weapons\\Kriss\\Kriss_%s_hunter.nif' % n))
# .45 ACP like a real Vector: Honest Hearts' .45 Auto (HonestHearts.esm is our 4th master, index 03)
AMMO = 0x0300947B                     # NVDLC02Ammo45Auto
vec.set('NAM0', fid(0x03009E70))       # NVDLC02AmmoList45Auto (all .45 Auto kinds)
_dn = bytearray(vec.get('DNAM')); struct.pack_into('<f', _dn, 64, 20.0); struct.pack_into('<f', _dn, 88, 20.0); vec.set('DNAM', bytes(_dn))   # 1200 rounds a minute, like the real one

# ---------------------------------------------------------------- Hunter
NPC_ID = new()
npc = FNV['CorporalFarber'].copy(); npc.fid = NPC_ID
npc.set('EDID', z('FNVVRMCHunter')); npc.set('FULL', z('Hunter'))
acbs = bytearray(npc.get('ACBS'))
flags = struct.unpack_from('<I', acbs, 0)[0] | 0x02 | 0x20          # essential, unique
flags &= ~0x80                                                   # fixed level
struct.pack_into('<I', acbs, 0, flags); struct.pack_into('<h', acbs, 8, 30)
npc.set('ACBS', bytes(acbs))
subs = []
for s, d in npc.subs:
    if s in ('CNTO', 'COED', 'PKID'): continue
    subs.append([s, d])
    if s == 'EAMT' or (s == 'RNAM' and not any(x[0] == 'EAMT' for x in npc.subs)):
        for item, n in ((ARM_ID, 1), (HLM_ID, 1), (VEC_ID, 2), (AMMO, 400)):   # two Vectors: he dual-wields them (Ambidex Coprocessor)
            subs.append(['CNTO', fid(item) + struct.pack('<i', n)])
    if s == 'AIDT':
        subs.append(['PKID', fid(FNV['DefaultSandboxEditorLocation256NoSleepOrWander'].fid)])
npc.subs = subs
npc.set('DATA', struct.pack('<I7B', 300, 6, 6, 10, 5, 6, 6, 6))
npc.set('NAM6', f32(1.17))   # a foot taller than an average man
skills = [40, 40, 50, 50, 45, 85, 60, 65, 75, 90, 55, 40, 60, 60]
npc.set('DNAM', bytes(skills) + bytes(14))

# ---------------------------------------------------------------- dialogue
QST_ID = new()
qst = Rec('QUST', QST_ID, subs=[['EDID', z('FNVVRMCHunterDialogue')], ['FULL', z('Hunter')],
                                 ['DATA', bytes([0x11, 60, 0, 0]) + f32(0.0)]])

def cond_is_hunter(): return struct.pack('<B3sfHHIIII', 0, b'\0\0\0', 1.0, 72, 0, NPC_ID, 0, 0, 0)

def split(text, lim=150):
    parts, cur = [], ''
    for snt in re.findall(r'[^.!?]+[.!?]+\s*', text.strip() + ' '):
        if cur and len(cur) + len(snt) > lim: parts.append(cur.strip()); cur = ''
        cur += snt
    if cur.strip(): parts.append(cur.strip())
    return parts

SCHR0 = bytes(20)[:18] + b'\x01\x00'
def info(text, prompt=None, choices=(), goodbye=False, script_set=False, greeting=False):
    r = Rec('INFO', new(), subs=[['DATA', bytes([0, 0, 0x01 if goodbye else 0, 0])], ['QSTI', fid(QST_ID)],
                                 ['PNAM', fid(0)]])
    for n, line in enumerate(split(text), 1):
        r.subs += [['TRDT', struct.pack('<IiI B3s I B3s', 0, 50, 0, n, b'\0\0\0', 0, 1, b'\0\0\0')],
                   ['NAM1', z(line)], ['NAM2', b'\0'], ['NAM3', b'\0']]
    r.subs.append(['CTDA', cond_is_hunter()])
    for c in choices: r.subs.append(['TCLT', fid(c)])
    if script_set:   # set FNVVRMCHunterChrome to 1  (compiled exactly like the game's own result scripts)
        r.subs += [['SCHR', struct.pack('<IIIIHH', 0, 1, 11, 0, 0, 1)], ['SCDA', bytes.fromhex('1500070047010002002031')],
                   ['SCTX', b'set FNVVRMCHunterChrome to 1'], ['SCRO', fid(GLOB_ID)]]
    else:
        r.subs.append(['SCHR', SCHR0])
    r.subs += [['NEXT', b''], ['SCHR', SCHR0]]
    if prompt: r.subs.append(['RNAM', z(prompt)])
    r.subs.append(['ANAM', fid(NPC_ID)])
    return r

T_CHROME, T_OPEN, T_BURNED, T_BYE = new(), new(), new(), new()
ALL = (T_CHROME, T_OPEN, T_BURNED, T_BYE)
LINES = {
    T_CHROME: ('FNVVRMCHunterTopicChrome', 'What kind of chrome do you have?', "Everything you need.", True, True),   # (2.18.34: ends the talk - FNVR.dll opens the ripperdoc after)
    T_OPEN: ('FNVVRMCHunterTopicOpened', 'When did you open this place?',
             "After the first battle of Hoover Dam. I barely survived an encounter with the man they now call the Burned Man. "
             "They brought me here and patched me up, leaving me more machine than man. "
             "The docs are too busy to mess with chroming people, so I decided to fill their shoes. "
             "I just have to run the program and the autodoc does the hacking and slashing on you. "
             "Can't complain though. Without it I wouldn't be alive, and with it the NCR and I are much better off. "
             "Even the everyday locals have been chroming up lately, to be prepared for when the Legion comes. "
             "I've even heard the Legion might have a chromedoc of their own. "
             "Anyway, you look like you could use some more plating. Helps with the whole getting shot thing.", False, False),
    T_BURNED: ('FNVVRMCHunterTopicBurnedMan', 'You fought the Burned Man?',
               "Yeah. He was Caesar's right-hand man at the time. My Rangers were holding off the Legion, and when they rushed us, Graham and I got into it. "
               "Lost a lot of good men that day. Both sides just had bodies everywhere. "
               "Almost like leadership thought they weren't sending us there to die. "
               "Sorry, it's hard to go back to that day. Lost a lot of brothers for nothing, just so we could go and fight them another day. "
               "When they retrieved my body they realized I wasn't dead like the rest of First Company, so they brought me here, and the rest is history. "
               "I've been holding down the fort here against any Fiends or Legion that wander too far from home. "
               "Even the Fiends have chrome now. Jesus, what's next? Chromed-out Deathclaws?", False, False),
    T_BYE: ('FNVVRMCHunterTopicGoodbye', 'Goodbye.', "See you later, kid.", False, True),
}

dial_items = []
# GREETING: Lonesome Road's own copy of the topic (it already lists the base game's and LR's quests) + ours
greet = LR['GREETING'].copy(); greet.subs.append(['QSTI', fid(QST_ID)])
g_info = info("So you're the Courier I've heard so much about. Thought you'd be taller.", choices=ALL)
dial_items += [greet, Grup(0xC8, 7, [g_info])]
for t in ALL:
    edid, topic, text, scr, bye = LINES[t]
    d = Rec('DIAL', t, subs=[['EDID', z(edid)], ['QSTI', fid(QST_ID)], ['FULL', z(topic)], ['PNAM', f32(50.0)], ['DATA', b'\0\0']])
    i = info(text, prompt=topic, choices=() if bye else ALL, goodbye=bye, script_set=scr)
    dial_items += [d, Grup(t, 7, [i])]

# ---------------------------------------------------------------- placed in the New Vegas Medical Clinic's operating room, by the Auto-Doc
# Hunter stands in the cleared lecture corner, the new Auto-Doc at his side
HUNTER_POS = (2050.0, -90.0, 10114.0, 0.0, 0.0, 0.0)
HUNTER_AUTODOC = (2020.0, -255.0, 10190.0, 0.0, 0.0, 1.57)   # (the model sits 78 above its centre)
REF_ID = new()
achr = Rec('ACHR', REF_ID, flags=0x400, subs=[['EDID', z('FNVVRMCHunterREF')], ['NAME', fid(NPC_ID)],
                                              ['DATA', f32(*HUNTER_POS)]])
cellov = cell.copy()

# (2.13.2 additions - new form IDs come after the ones above so saves keep Hunter)
# the greeting once you've met him
g_info2 = info("My favorite Courier returns. How can I help you today?", choices=ALL)
g_info2.set('PNAM', fid(g_info.fid))
# first meeting only: GetTalkedToPC == 0
g_info.subs.insert([i for i, x in enumerate(g_info.subs) if x[0] == 'CTDA'][0] + 1,
                   ['CTDA', struct.pack('<B3sfHHIIII', 0, b'\0\0\0', 0.0, 50, 0, 0, 0, 0, 0)])
dial_items[1].items.append(g_info2)

# an Auto-Doc beside him (the clinic's own Auto-Doc model, as a plain static)
_, objs = read_plugin(UP + 'FalloutNV.esm', want={'ACTI', 'CONT'})
FNV_CONT = {r.edid(): r for r in walk(objs) if r.typ == 'CONT'}
ad = [r for r in walk(objs) if r.edid() == 'MedicalClinicAutoDoc'][0]
STAT_ID = new()
adstat = Rec('STAT', STAT_ID, subs=[['EDID', z('FNVVRMCHunterAutoDoc')], ['OBND', ad.get('OBND')], ['MODL', ad.get('MODL')]])
AD_REF = new()
adref = Rec('REFR', AD_REF, subs=[['NAME', fid(STAT_ID)], ['DATA', f32(*HUNTER_AUTODOC)]])

# the lecture corner of the operating room cleared: the medical student, the chalkboards and the chairs (initially disabled)
GONE = ('NVMedicalStudentAM', 'Chalkboard02', 'ChalkboardDirty02', 'BlackboardMarker', 'SchoolChairDirty01', 'NavalChair01F')
objn = pickle.load(open('/home/claude/hunter/data/objnames.pkl', 'rb'))
objn.update({r.fid: (r.typ, r.edid()) for r in walk(small)})
def cell_children(items, cf):
    for x in items:
        if isinstance(x, Grup):
            if x.gtype == 6 and x.label == cf: return x
            g = cell_children(x.items, cf)
            if g: return g
kids = cell_children(cells, 0xED19F)
pers, temp = [achr], [adref]
for g in kids.items:
    for r in walk(g.items):
        if r.typ not in ('REFR', 'ACHR') or not r.get('DATA'): continue
        p = struct.unpack('<6f', r.get('DATA'))
        base = objn.get(struct.unpack('<I', r.get('NAME'))[0], (None, None))[1]
        if base in GONE and 1880 < p[0] < 2176 and -400 < p[1] < 60 and abs(p[2] - 10112) < 150:
            o = r.copy(); o.flags |= 0x800
            (pers if g.gtype == 8 else temp).append(o)
            print('  disabled', base, [round(v) for v in p[:3]])
# Boba: Hunter's cyberdog (Rex's cyberdog body, his own dog: NCR, essential, stays by Hunter)
_, crea = read_plugin(UP + 'FalloutNV.esm', want={'CREA'})
rex = [r for r in walk(crea) if r.edid() == 'Rex'][0]
BOBA_ID = new()
boba = rex.copy(); boba.fid = BOBA_ID
subs = []
for s_, d_ in boba.subs:
    if s_ in ('SCRI', 'PKID', 'SNAM'): continue
    subs.append([s_, d_])
    if s_ == 'ACBS':
        subs.append(['SNAM', fid(FNV['NCRFactionNV'].fid) + bytes(4)])
        subs.append(['SNAM', fid(0x7E26A) + bytes(4)])   # CreatureHitDog
    if s_ == 'AIDT':
        subs.append(['PKID', fid(FNV['DefaultSandboxEditorLocation256NoSleepOrWander'].fid)])
boba.subs = subs
boba.set('EDID', z('FNVVRMCBoba')); boba.set('FULL', z('Boba'))
boba.set('NIFZ', b'eyessetyellow.nif\0boba.nif\0boba_skullcap.nif\0\0')   # black metal body, red glass over the brain
ac = bytearray(boba.get('ACBS')); struct.pack_into('<I', ac, 0, struct.unpack_from('<I', ac, 0)[0] | 0x02); boba.set('ACBS', bytes(ac))
BOBA_REF = new()
bobaref = Rec('ACRE', BOBA_REF, flags=0x400, subs=[['EDID', z('FNVVRMCBobaREF')], ['NAME', fid(BOBA_ID)],
                                                  ['DATA', f32(2120.0, -40.0, 10114.0, 0.0, 0.0, 3.6)]])
pers.append(bobaref)
# a footlocker with a spare set of his gear, lock level 100 (Very Hard)
fl = FNV_CONT['Footlocker01Empty'].copy()
CHEST_ID = new(); fl.fid = CHEST_ID; strip_hashes(fl)
fl.subs = [x for x in fl.subs if x[0] not in ('CNTO', 'COED', 'SCRI')]
fl.set('EDID', z('FNVVRMCHunterFootlocker')); fl.set('FULL', z("Hunter's Footlocker"))
i_ = [k for k, x in enumerate(fl.subs) if x[0] == 'MODL'][0] + 1
for item, n_ in ((ARM_ID, 1), (HLM_ID, 1), (VEC_ID, 1), (AMMO, 200)):
    fl.subs.insert(i_, ['CNTO', fid(item) + struct.pack('<i', n_)]); i_ += 1
CHEST_REF = new()
chestref = Rec('REFR', CHEST_REF, flags=0x400, subs=[['EDID', z('FNVVRMCHunterFootlockerREF')], ['NAME', fid(CHEST_ID)], ['XLOC', bytes([100, 0, 0, 0]) + fid(0) + bytes(12)],
                                        ['DATA', f32(2140.0, -300.0, 10112.0, 0.0, 0.0, 4.71)]])
pers.append(chestref)   # (persistent: FNVR.dll makes it yours once you've told Hunter Caesar is dead)
ENCH_ID = new()
ench = Rec('ENCH', ENCH_ID, subs=[['EDID', z('FNVVRMCHunterGearEnch')], ['FULL', z("Hunter's Chrome-Lined Gear")],
                                  ['ENIT', struct.pack('<IIIB3s', 3, 0, 0, 0, b'\0\0\0')],          # apparel enchantment
                                  ['EFID', fid(0x6AA5D)], ['EFIT', struct.pack('<IIIIi', 20, 0, 0, 0, 14)],   # IncreaseCritChance +20
                                  ['EFID', fid(0xF3D42)], ['EFIT', struct.pack('<IIIIi', 2, 0, 0, 0, 16)]])   # Regen: 2 health a second
light_and_enchanted(arm, ENCH_ID); light_and_enchanted(hlm, ENCH_ID)
cell_grp = Grup(b'CELL', 0, [Grup(7, 2, [Grup(6, 3, [cellov, Grup(0xED19F, 6, [Grup(0xED19F, 8, pers), Grup(0xED19F, 9, temp)])])])])

# ---------------------------------------------------------------- (2.13.4) after every DLC: Joshua Graham, the scriptures, the key
KEY_ID = new()
_, keys = read_plugin(UP + 'FalloutNV.esm', want={'KEYM'})
key = [r for r in walk(keys) if r.edid() == 'VFSVanGraffKey'][0].copy(); key.fid = KEY_ID   # (an ordinary key: model, icons, sounds)
key.set('EDID', z('FNVVRMCHunterFootlockerKey')); key.set('FULL', z("Hunter's Footlocker Key"))
fl.subs.insert([k for k, x in enumerate(fl.subs) if x[0] == 'CNTO'][-1] + 1, ['CNTO', fid(0x0000000F) + struct.pack('<i', 10000)])   # 10,000 caps
chestref.set('XLOC', bytes([100, 0, 0, 0]) + fid(KEY_ID) + bytes(12))
T_GRAHAM, T_SCRIPT = new(), new()
def qdone(q, orflag=False):   # GetQuestCompleted <quest> == 1
    return ['CTDA', struct.pack('<B3sfHHIIII', 0x01 if orflag else 0, b'\0\0\0', 1.0, 546, 0, q, 0, 0, 0)]
ALL_DLCS = [qdone(0x04000FC1),                                   # Dead Money: Heist of the Centuries
            qdone(0x03008A36, True), qdone(0x03008A37),          # Honest Hearts: Crush the White Legs OR Flight from Zion
            qdone(0x05002FCC),                                   # Old World Blues: Old World Blues
            qdone(0x01003615, True), qdone(0x0100BF03)]          # Lonesome Road: The End OR The Apocalypse
gi = info("I wouldn't expect him to remember me. After his centurions went down under the .50s' cover fire, he could only see red. "
          "Caesar would have him killed for his failure to take the dam, so everything else from that day was probably lost to him. "
          "I've heard he reads the scriptures. Maybe God can forgive him. But I can't. "
          "Colossians 3:13. \"Bear with each other and forgive one another if any of you has a grievance against someone. "
          "Forgive as the Lord forgave you.\"", prompt="I've seen Joshua Graham. He didn't mention you.", choices=(T_SCRIPT,) + ALL)
for c in ALL_DLCS: gi.subs.insert([k for k, x in enumerate(gi.subs) if x[0] == 'CTDA'][-1] + 1, c)
si = info("The Bible holds many words of guidance for us, in times of peace and in times of war. "
          "Love your neighbor, and forgive those who have transgressed against you. "
          "All that is to say, I may never forgive the Legion or Caesar for what happened to me. "
          "I will never know the feeling of holding something in my hands again, or of dirt under my bare feet. "
          "They took that away from me on the orders of a coward. "
          "My fight is over, Courier, but yours isn't. Not till the dam is secured and the Legion is no more. "
          "I want you to have this. You've done the Mojave a service. The NCR itself won't show you appreciation, but I can. "
          "May the Holy Spirit guide you to him, and good luck. You're gonna need it.",
          prompt="So you've read the scriptures too, then?", choices=ALL)
si.set('DATA', bytes([0, 0, 0x04, 0]))   # (say once: the key is given one time)
# (the key itself is handed over by FNVR.dll when this answer is on screen - "I want you to have this")
dial_items += [Rec('DIAL', T_GRAHAM, subs=[['EDID', z('FNVVRMCHunterTopicGraham')], ['QSTI', fid(QST_ID)], ['FULL', z("I've seen Joshua Graham. He didn't mention you.")], ['PNAM', f32(50.0)], ['DATA', b'\0\0']]),
               Grup(T_GRAHAM, 7, [gi]),
               Rec('DIAL', T_SCRIPT, subs=[['EDID', z('FNVVRMCHunterTopicScripture')], ['QSTI', fid(QST_ID)], ['FULL', z("So you've read the scriptures too, then?")], ['PNAM', f32(50.0)], ['DATA', b'\0\0']]),
               Grup(T_SCRIPT, 7, [si])]
# (2.13.5) Caesar dead (GetDeadCount Caesar >= 1)
T_CAESAR = new()
CAESAR = 0x00121FEF   # FortCaesar (the NPC)
ci = info("Good, that'll slow 'em down. Won't bring my friends back, or my arms. Or my legs. "
          "But it can bring some peace to Boone, after all the horrors he had to witness and the loss he had to bear. "
          "Lanius is next in line, the only one they'll listen to the way they listened to Caesar. "
          "With them both gone, the Legion will fall, and maybe the Mojave will finally be rid of their filth. "
          "Next the Fiends and the raiders. Maybe with a robot army those goals wouldn't seem so far away. "
          "Oh well, there isn't one of those anywhere around here. But there is some new chrome, if you want to take a look.",
          prompt="Caesar is dead. I killed him.", choices=ALL)
ci.set('DATA', bytes([0, 0, 0x04, 0]))   # (said once)
ci.subs.insert([k for k, x in enumerate(ci.subs) if x[0] == 'CTDA'][-1] + 1,
               ['CTDA', struct.pack('<B3sfHHIIII', 0x60, b'\0\0\0', 1.0, 84, 0, CAESAR, 0, 0, 0)])
dial_items += [Rec('DIAL', T_CAESAR, subs=[['EDID', z('FNVVRMCHunterTopicCaesar')], ['QSTI', fid(QST_ID)], ['FULL', z("Caesar is dead. I killed him.")], ['PNAM', f32(50.0)], ['DATA', b'\0\0']]),
               Grup(T_CAESAR, 7, [ci])]
# (2.13.6) the NCR, the Legion, and Legion ears for caps
T_NCR, T_LEGION, T_EARS = new(), new(), new()
def topic(t, edid, text):
    return Rec('DIAL', t, subs=[['EDID', z(edid)], ['QSTI', fid(QST_ID)], ['FULL', z(text)], ['PNAM', f32(50.0)], ['DATA', b'\0\0']])
def cond(fn, p1, p2=0, op=0, val=1.0, runon=0, orflag=False):
    return ['CTDA', struct.pack('<B3sfHHIIII', op | (0x01 if orflag else 0), b'\0\0\0', val, fn, 0, p1, p2, runon, 0)]
def add_conds(r, cs):
    for c in cs: r.subs.insert([k for k, x in enumerate(r.subs) if x[0] == 'CTDA'][-1] + 1, c)
ni = info("I joined when I was a kid. Get food and shelter, learn to keep your head on your shoulders. "
          "Then we started expanding our borders. I joined the Rangers, and more and more death followed wherever we went. "
          "We slaughtered the Brotherhood at HELIOS One, and then the Legion got on our radar, and the rest is history. A very painful history. "
          "They have good intentions, and compared to the competition, well, there isn't much to debate.",
          prompt="How do you feel about the NCR?", choices=ALL)
li = info("Took everything from me. Enough said. Killers, rapists, pedophiles... every sin you can think of, they live for. "
          "Give me Legion ears and I'll give you caps.", prompt="How do you feel about the Legion?", choices=ALL)
LEGION_EAR, REP_NCR = 0x00125F4C, 0x000F43DE
# NCR standing from the raw numbers (GetReputation RepNVNCR: axis 1 fame, 0 infamy). The NCR's scale is 80, so its levels
# start at 12 / 40 / 80 (15% / 50% / 100%): Accepted / Liked / Idolized, Shunned / Hated / Vilified the same way for infamy.
FAME = lambda op, v: cond(573, REP_NCR, 1, op=op, val=v)
INFAMY = lambda op, v, orflag=False: cond(573, REP_NCR, 0, op=op, val=v, orflag=orflag)
GOOD_NCR = [FAME(0x60, 40.0), INFAMY(0x80, 12.0)]          # liked: fame >= 40, infamy < 12
IDOLIZED_NCR = [FAME(0x60, 80.0), INFAMY(0x80, 12.0)]      # idolized: fame >= 80, infamy < 12
HAS_EARS = [cond(47, LEGION_EAR, 0, op=0x60, val=1.0, runon=1)]   # the player (the one talked to) has a Legion ear
# the bounty depends on what the NCR thinks of you (FNVR.dll sees "<n> caps an ear" and makes the trade):
# idolized 400, liked 250, anything less (neutral, hated) 100
ei = info("Another pile of Legion dogs put down. For a hero of the Republic, 400 caps an ear. Keep 'em coming.",
          prompt="I've got some Legion ears for you.", choices=ALL)
add_conds(ei, HAS_EARS + IDOLIZED_NCR)
ei2 = info("Good work. The NCR speaks well of you. 250 caps an ear.", prompt="I've got some Legion ears for you.", choices=ALL)
add_conds(ei2, HAS_EARS + GOOD_NCR)
ei2.set('PNAM', fid(ei.fid))
ei3 = info("The NCR doesn't think much of you, but a dead legionary is a dead legionary. 100 caps an ear.",
           prompt="I've got some Legion ears for you.", choices=ALL)
add_conds(ei3, HAS_EARS)
ei3.set('PNAM', fid(ei2.fid))
# 50 ears clear your name with the NCR (back to Liked) - FNVR.dll sees his answer and makes the change
T_CLEAR = new()
xi = info("Fifty ears. That's a lot of dead legionaries. I'll talk to command. Consider your record with the NCR cleaned up.",
          prompt="[Give 50 Legion ears] Can you put in a good word for me with the NCR?", choices=ALL)
add_conds(xi, [cond(47, LEGION_EAR, 0, op=0x60, val=50.0, runon=1),     # 50 ears or more
               cond(573, REP_NCR, 1, op=0x80, val=40.0, orflag=True),     # and not liked yet: fame < 40 OR
               INFAMY(0x60, 12.0)])                                       #   infamy >= 12
dial_items += [topic(T_CLEAR, 'FNVVRMCHunterTopicClearName', "[Give 50 Legion ears] Can you put in a good word for me with the NCR?"), Grup(T_CLEAR, 7, [xi])]
dial_items += [topic(T_NCR, 'FNVVRMCHunterTopicNCR', 'How do you feel about the NCR?'), Grup(T_NCR, 7, [ni]),
               topic(T_LEGION, 'FNVVRMCHunterTopicLegion', 'How do you feel about the Legion?'), Grup(T_LEGION, 7, [li]),
               topic(T_EARS, 'FNVVRMCHunterTopicEars', "I've got some Legion ears for you."), Grup(T_EARS, 7, [ei, ei2, ei3])]

# (2.13.7) Fiend ears: every Fiend drops one (FNVR.dll puts it on the body), Hunter pays 50 caps each
_, misc = read_plugin(UP + 'FalloutNV.esm', want={'MISC'})
FEAR_ID = new()
fear = [r for r in walk(misc) if r.edid() == 'LegionEar'][0].copy(); fear.fid = FEAR_ID
fear.subs = [x for x in fear.subs if x[0] != 'SCRI']
fear.set('EDID', z('FNVVRMCFiendEar')); fear.set('FULL', z('Fiend Ear'))
T_FIEND = new()
fi = info("Fiends. Chromed-up junkies with a death wish. 50 caps a Fiend ear, and the Mojave's a little safer.",
          prompt="I've got some Fiend ears for you.", choices=ALL)
add_conds(fi, [cond(47, FEAR_ID, 0, op=0x60, val=1.0, runon=1)])
dial_items += [topic(T_FIEND, 'FNVVRMCHunterTopicFiendEars', "I've got some Fiend ears for you."), Grup(T_FIEND, 7, [fi])]

# (2.18.5) Hunter as a companion: bring him 50 Legion ears. FNVVRMCHunterMate: 0 not yet, 3 just agreed (FNVR.dll takes the
# 50 ears, makes him your teammate and gives you his perk, then sets 1), 1 following you, 2 waiting at the clinic
MATE_ID = new(); HEARTDAY_ID = new()
mateg = Rec('GLOB', MATE_ID, subs=[['EDID', z('FNVVRMCHunterMate')], ['FNAM', b's'], ['FLTV', f32(0.0)]])
heartg = Rec('GLOB', HEARTDAY_ID, subs=[['EDID', z('FNVVRMCHunterHeartDay')], ['FNAM', b'f'], ['FLTV', f32(-1.0)]])
PERK2_ID = new()
perk2 = Rec('PERK', PERK2_ID, subs=[['EDID', z('FNVVRMCPerkSecondHeart')], ['FULL', z('Second Heart')],
    ['DESC', z("With Hunter at your side: when your health runs out, a second heart kicks in - you're back to full health and "
               "go into Chrome Overload. Once a day.")],
    ['ICON', z('interface\\icons\\pipboyimages\\perks\\perk_lifegiver.dds')], ['DATA', bytes([0, 1, 1, 0, 0])]])
_, packs = read_plugin(UP + 'FalloutNV.esm', want={'PACK'})
fol = [r for r in walk(packs) if r.edid() == 'DefaultFollowPlayerClose'][0].copy()
FOLLOW_ID = new(); fol.fid = FOLLOW_ID; fol.set('EDID', z('FNVVRMCHunterFollow'))
fol.subs.insert([k for k, x in enumerate(fol.subs) if x[0] == 'PTDT'][0] + 1, cond(74, MATE_ID, 0, op=0, val=1.0))   # (only while he's with you)
first_pk = [k for k, x in enumerate(npc.subs) if x[0] == 'PKID'][0]
npc.subs.insert(first_pk, ['PKID', fid(FOLLOW_ID)])   # (first in his list: it wins while it applies)

def set_mate(r, v):   # result script: set FNVVRMCHunterMate to v (one digit; compiled the way the game compiles it)
    k = [i for i, x in enumerate(r.subs) if x[0] == 'SCHR'][0]   # (the begin script's header, before NEXT)
    r.subs[k:k + 1] = [['SCHR', struct.pack('<IIIIHH', 0, 1, 11, 0, 0, 1)], ['SCDA', bytes.fromhex('15000700470100020020') + bytes([0x30 + v])],
                       ['SCTX', ('set FNVVRMCHunterMate to %d' % v).encode()], ['SCRO', fid(MATE_ID)]]
T_JOIN, T_WAIT, T_REJOIN = new(), new(), new()
JOIN_PROMPT = "[Give 50 Legion ears] I'm clearing the Legion out of the Mojave. Want in?"
ji = info("You're serious about getting that filth out of the Mojave, huh. It's enough to make me want to come back from retirement "
          "and give you a helping hand. What can stop two chromed out chooms anyway?", prompt=JOIN_PROMPT, choices=ALL)
add_conds(ji, [cond(47, LEGION_EAR, 0, op=0x60, val=50.0, runon=1), cond(74, MATE_ID, 0, op=0, val=0.0)])
set_mate(ji, 3)
wi = info("Alright. I'll head back to the clinic. You know where to find me, choom.", prompt="Head back to the clinic for now.", choices=ALL)
add_conds(wi, [cond(74, MATE_ID, 0, op=0, val=1.0)]); set_mate(wi, 2)
ri = info("Back in action. Lead the way.", prompt="Let's get back to work.", choices=ALL)
add_conds(ri, [cond(74, MATE_ID, 0, op=0, val=2.0)]); set_mate(ri, 1)
dial_items += [topic(T_JOIN, 'FNVVRMCHunterTopicJoin', JOIN_PROMPT), Grup(T_JOIN, 7, [ji]),
               topic(T_WAIT, 'FNVVRMCHunterTopicWait', "Head back to the clinic for now."), Grup(T_WAIT, 7, [wi]),
               topic(T_REJOIN, 'FNVVRMCHunterTopicRejoin', "Let's get back to work."), Grup(T_REJOIN, 7, [ri])]

# every answer offers the full list of his topics (each only shows when its conditions are met); Goodbye stays last
TOPICS = [T_CHROME, T_OPEN, T_BURNED, T_NCR, T_LEGION, T_EARS, T_CLEAR, T_FIEND, T_GRAHAM, T_CAESAR, T_JOIN, T_WAIT, T_REJOIN, T_BYE]
for r in walk(dial_items):
    if r.typ == 'INFO' and any(x[0] == 'TCLT' for x in r.subs):
        first = [k for k, x in enumerate(r.subs) if x[0] == 'TCLT'][0]
        extra = [fid(T_SCRIPT)] if r is gi else []
        r.subs = [x for x in r.subs if x[0] != 'TCLT']
        r.subs[first:first] = [['TCLT', t] for t in extra + [fid(t) for t in TOPICS]]

# (2.18.6) the first time you reach the Fort with him as your companion: FNVR.dll sets FNVVRMCHunterFortSaid and has him start
# this conversation (topic FNVVRMCHunterTopicFort). Added after the topic lists above are filled in: these keep their own choices.
FORTSAID_ID = new()
fortg = Rec('GLOB', FORTSAID_ID, subs=[['EDID', z('FNVVRMCHunterFortSaid')], ['FNAM', b's'], ['FLTV', f32(0.0)]])
T_FORT, T_F_PLAN, T_F_HEAR, T_F_DOC = new(), new(), new(), new()
P_PLAN, P_HEAR = "Sounds like a plan.", "Actually, I wanna hear him out."
P_DOC = "Wonder if we'll see that Legion ripperdoc you mentioned. Could compare your work."
fo = info("Really gonna zero Caesar today? Never thought I'd live to see the day. Maybe my brothers' deaths really will be for "
          "something more than a dam. This place could use some more red. What do you think, Six?", choices=(T_F_PLAN, T_F_HEAR, T_F_DOC))
fp = Rec('INFO', new(), subs=[['DATA', bytes([0, 0, 0x01, 0])], ['QSTI', fid(QST_ID)], ['PNAM', fid(0)],
                              ['CTDA', cond_is_hunter()], ['SCHR', SCHR0], ['NEXT', b''], ['SCHR', SCHR0], ['RNAM', z(P_PLAN)], ['ANAM', fid(NPC_ID)]])
fh = info("Intel first, then we kill the gonk. Fine, I guess. Just don't get any ideas from the gonk - head full of lies and old world junk.",
          prompt=P_HEAR, goodbye=True)
fd = info("Yeah, right. These guys look like he just cut 'em up and bolted the stuff on 'em. He's probably never even heard of an "
          "Auto-Doc before - only a couple of 'em outside of Big Mountain that I know of, and definitely the only one around the dam. "
          "Crazy gonk. Wouldn't mind finding out their supplier, though. As far as I know there's only one courier that would be "
          "supplying the Legion and could get into and out of Big Mountain. The NCR would pay a good sum if we stop the Legion "
          "from being able to chrome up, and have actual evidence of who's supplying them.", prompt=P_DOC, choices=(T_F_PLAN, T_F_HEAR))
dial_items += [topic(T_FORT, 'FNVVRMCHunterTopicFort', 'The Fort'), Grup(T_FORT, 7, [fo]),
               topic(T_F_PLAN, 'FNVVRMCHunterTopicFortPlan', P_PLAN), Grup(T_F_PLAN, 7, [fp]),
               topic(T_F_HEAR, 'FNVVRMCHunterTopicFortHear', P_HEAR), Grup(T_F_HEAR, 7, [fh]),
               topic(T_F_DOC, 'FNVVRMCHunterTopicFortDoc', P_DOC), Grup(T_F_DOC, 7, [fd])]

# (2.18.7) Ripper on the Hill: asking Hunter about the Legion's ripperdoc at the Fort starts it. Judas, the Legion's ripper, works
# in the Weather Monitoring Station at the Fort, with a Big MT Auto-Doc. He talks first when you walk in (FNVR.dll starts it).
# Learn from him that Ulysses supplies the Legion (then Hunter speaks up and it's a fight) - kill him or take the supply report off his body and the quest is done.
# FNVR.dll runs the quest stages and objectives, the fights and the ripperdoc (globals below).
def glob_rec(edid, v=0.0, t=b's'):
    g = Rec('GLOB', new(), subs=[['EDID', z(edid)], ['FNAM', t], ['FLTV', f32(v)]]); return g
g_start = glob_rec('FNVVRMCRipperStart')   # 1: start the quest (Hunter's answer), 2: started
g_met = glob_rec('FNVVRMCJudasMet')        # 1: Judas has spoken to you
g_act = glob_rec('FNVVRMCJudasAct')        # 1: he attacks you, 2: he named Ulysses (quest done)
def set_glob(r, g, v):   # result script: set <global> to v (one digit), compiled the way the game does it
    k = [i for i, x in enumerate(r.subs) if x[0] == 'SCHR'][0]
    r.subs[k:k + 1] = [['SCHR', struct.pack('<IIIIHH', 0, 1, 11, 0, 0, 1)], ['SCDA', bytes.fromhex('15000700470100020020') + bytes([0x30 + v])],
                       ['SCTX', ('set %s to %d' % (g.edid(), v)).encode()], ['SCRO', fid(g.fid)]]
set_glob(fd, g_start, 1)
# (2.18.11) the question stays in his topics at the Fort until the quest is started - picking another answer first no longer loses it
add_conds(fd, [cond(74, FORTSAID_ID, 0, op=0, val=1.0), cond(74, g_start.fid, 0, op=0, val=0.0), cond(74, g_met.fid, 0, op=0, val=0.0)])   # (2.18.28: gone once you've found Judas)
for r_ in walk(dial_items):
    if r_.typ == 'INFO' and r_.get('ANAM') == fid(NPC_ID) and any(x[0] == 'TCLT' and x[1] == fid(T_BYE) for x in r_.subs):
        k_ = [i for i, x in enumerate(r_.subs) if x[0] == 'TCLT' and x[1] == fid(T_BYE)][0]
        r_.subs.insert(k_, ['TCLT', fid(T_F_DOC)])

# the supply report on his body
_, notes = read_plugin(UP + 'FalloutNV.esm', want={'NOTE', 'NPC_'})
NOTE_ID = new()
note = Rec('NOTE', NOTE_ID, subs=[['EDID', z('FNVVRMCUlyssesReport')], ['OBND', bytes(12)], ['FULL', z('Ulysses BMT Supply Report')], ['DATA', b'\x01'],
    ['TNAM', z("BMT SUPPLY REPORT\r\nFor: the Legion's ripper, the Fort\r\nCourier: Ulysses\r\n\r\n"
               "Delivered:\r\n- One Auto-Doc, Big Mountain make. Robobrains carried it halfway; slaves the rest of the way up the hill.\r\n"
               "- Cybernetic limbs, dermal plating and spare servos from the Think Tank's stores.\r\n"
               "- Power cells, surgical tools and parts for the Auto-Doc.\r\n\r\n"
               "Next run when the road allows. Tell no one where it comes from.\r\n- U.")]])
# Judas: a centurion in heavy armor, Hunter's height; not with any faction, he only fights when the talk goes wrong
NPCS = {r.edid(): r for r in walk(notes) if r.typ == 'NPC_'}
JUDAS_ID = new()
jud = NPCS['VHDCLCenturion1'].copy(); jud.fid = JUDAS_ID
js = []
for s_, d_ in jud.subs:
    if s_ in ('SCRI', 'CNTO', 'COED', 'PKID', 'SNAM', 'TPLT', 'INAM'): continue
    if s_ == 'ACBS':
        ac = bytearray(d_); fl_ = (struct.unpack_from('<I', ac, 0)[0] | 0x20) & ~0x80   # unique; a fixed level
        struct.pack_into('<I', ac, 0, fl_); struct.pack_into('<h', ac, 8, 30)
        if len(ac) >= 24: struct.pack_into('<H', ac, 22, 0)   # (nothing from a template)
        d_ = bytes(ac)
    if s_ == 'AIDT':
        ai = bytearray(d_); ai[0] = 0; ai[14] = 0; d_ = bytes(ai)   # unaggressive, helps nobody
    js.append([s_, d_])
    if s_ == 'AIDT':
        js.append(['PKID', fid(FNV['DefaultSandboxEditorLocation256NoSleepOrWander'].fid)])
k = [i for i, x in enumerate(js) if x[0] in ('AIDT', 'PKID')][0]
for item in (0xEE481, 0xEE483, 0x15430B, NOTE_ID):   # centurion armor and helmet, machete gladius, the report
    js.insert(k, ['CNTO', fid(item) + struct.pack('<i', 1)]); k += 1
js.insert(k, ['CNTO', fid(0x0000000F) + struct.pack('<i', 30)]); k += 1   # (2.18.22) 30 caps
jud.subs = js
jud.set('EDID', z('FNVVRMCJudas')); jud.set('FULL', z('Judas'))
jud.set('NAM6', f32(1.17))   # as tall as Hunter
# placed just inside the Weather Monitoring Station's door, facing it; the Auto-Doc beside him
WS_CELL = 0x12428F
JUDAS_REF = new()
jref = Rec('ACHR', JUDAS_REF, flags=0x400, subs=[['EDID', z('FNVVRMCJudasREF')], ['NAME', fid(JUDAS_ID)],
                                                 ['DATA', f32(2840.0, 720.0, 17408.0, 0.0, 0.0, 3.14159)]])
ADOC_REF = new()
aref = Rec('REFR', ADOC_REF, flags=0x400, subs=[['EDID', z('FNVVRMCJudasAutoDocREF')], ['NAME', fid(0x05004521)],   # Old World Blues' Auto-Doc
                                                ['DATA', f32(2630.0, 860.0, 17408.0, 0.0, 0.0, 4.71239)]])   # (2.18.30: on Judas's other side, the west, mirrored)
_, wcells = read_plugin(UP + 'FalloutNV.esm', want={'CELL'})
wscell = [r for r in walk(wcells) if r.typ == 'CELL' and r.fid == WS_CELL][0].copy()
ws_tmp = []   # (the ruined office chair where the Auto-Doc now stands: disabled)
objid_chairL = 0x3F37   # OfficeChairRuined01L
def _ws_children(items):
    for x in items:
        if isinstance(x, Grup):
            if x.gtype == 6 and x.label == WS_CELL: return x
            g = _ws_children(x.items)
            if g: return g
for g_ in _ws_children(wcells).items:
    for r_ in walk(g_.items):
        if r_.typ == 'REFR' and r_.get('DATA') and struct.unpack('<I', r_.get('NAME'))[0] == objid_chairL:
            p_ = struct.unpack('<6f', r_.get('DATA'))
            if abs(p_[0] - 2570) < 30 and abs(p_[1] - 785) < 30: o_ = r_.copy(); o_.flags |= 0x800; ws_tmp.append(o_); print('  disabled office chair', [round(v) for v in p_[:3]])
cell_grp.items[0].items.append(Grup(8, 3, [wscell, Grup(WS_CELL, 6, [Grup(WS_CELL, 8, [jref, aref])] + ([Grup(WS_CELL, 9, ws_tmp)] if ws_tmp else []))]))   # (block 7, sub-block 8)

# the quest
RQ_ID = new()
rq = Rec('QUST', RQ_ID, subs=[['EDID', z('FNVVRMCRipperOnTheHill')], ['FULL', z('Ripper on the Hill')], ['DATA', bytes([0x00, 60, 0, 0]) + f32(0.0)],
    ['INDX', struct.pack('<h', 10)], ['QSDT', b'\x00'], ['CNAM', z("Hunter thinks the Legion has a ripperdoc of its own at the Fort, and wonders who supplies their chrome. "
        "Only one courier gets in and out of Big Mountain - and the NCR would pay well for proof.")], ['SCHR', SCHR0],
    ['INDX', struct.pack('<h', 20)], ['QSDT', b'\x00'], ['CNAM', z("The Legion's ripper is a centurion named Judas, working out of the Fort's weather station with a Big Mountain Auto-Doc. "
        "Now to find out who supplies him.")], ['SCHR', SCHR0],
    ['INDX', struct.pack('<h', 100)], ['QSDT', b'\x01'], ['CNAM', z("Ulysses has been supplying the Legion's chrome from Big Mountain - the Auto-Doc and all the hardware in the Fort came through him.")], ['SCHR', SCHR0],
    ['QOBJ', struct.pack('<i', 10)], ['NNAM', z("Find the Legion's ripperdoc at the Fort.")],
    ['QOBJ', struct.pack('<i', 20)], ['NNAM', z("Find out who supplies the Legion's chrome.")]])

# his dialogue
def jinfo(text, prompt=None, choices=(), goodbye=False, conds=(), act=None, chrome=False):
    r = info(text, prompt=prompt, choices=choices, goodbye=goodbye, script_set=chrome)
    for x in r.subs:
        if x[0] == 'CTDA' and x[1] == cond_is_hunter(): x[1] = struct.pack('<B3sfHHIIII', 0, b'\0\0\0', 1.0, 72, 0, JUDAS_ID, 0, 0, 0)
        if x[0] == 'ANAM': x[1] = fid(JUDAS_ID)
    if conds: add_conds(r, conds)
    if act is not None: set_glob(r, g_act, act)
    return r
def silent(prompt, goodbye=True, conds=()):   # a choice he doesn't answer (it just ends the talk)
    r = Rec('INFO', new(), subs=[['DATA', bytes([0, 0, 0x01 if goodbye else 0, 0])], ['QSTI', fid(QST_ID)], ['PNAM', fid(0)],
                                 ['CTDA', struct.pack('<B3sfHHIIII', 0, b'\0\0\0', 1.0, 72, 0, JUDAS_ID, 0, 0, 0)],
                                 ['SCHR', SCHR0], ['NEXT', b''], ['SCHR', SCHR0], ['RNAM', z(prompt)], ['ANAM', fid(JUDAS_ID)]])
    if conds: add_conds(r, conds)
    return r
SPEECH = lambda v: cond(14, 43, 0, op=0x60, val=float(v), runon=1)                     # the player's Speech >= v
HUNTER_HERE = [cond(74, MATE_ID, 0, op=0, val=1.0),   # with you, and close: Hunter's GetDistance to the player < 2000
               ['CTDA', struct.pack('<B3sfHHIIII', 0x80, b'\0\0\0', 2000.0, 1, 0, 0x14, 0, 2, REF_ID)]]
CAESAR_DEAD = cond(84, CAESAR, 0, op=0x60, val=1.0)
LEGION = 0x000F43DD   # RepNVCaesarsLegion
LEGION_FRIEND = [cond(573, LEGION, 1, op=0x60, val=40.0), cond(573, LEGION, 0, op=0x80, val=12.0), cond(74, MATE_ID, 0, op=0x20, val=1.0)]   # liked, Hunter not with you (!= 1)
TJ = {k: new() for k in ('INTRO', 'HUNTER', 'NOREDS', 'CAESAR', 'LEAVE', 'WHO', 'ANSWER', 'BMT', 'CHROME')}
PR = {'HUNTER': "(Hunter) So you're the Legion's ripper. With a rig like that, I'd expect some nicer-looking installs on the reds outside.",
      'NOREDS': "Not any reds left after our walk through the Fort. Not even Caesar.",
      'CAESAR': "Caesar wanted to see me, and nobody seemed to mind my friend here. Think they were scared of him.",
      'LEAVE': "[Leave]",
      'WHO': "[Speech 69] So who's supplying you with all this anyway? Even the NCR doesn't have an Auto-Doc like that.",
      'ANSWER': "[Speech 75] Didn't answer my question.",
      'BMT': "I've been to Big Mountain before, and left.",
      'CHROME': "I'm looking for chrome."}
FIRST = (TJ['HUNTER'], TJ['CHROME'], TJ['LEAVE'])
OPENING = ("Looks like you aren't supposed to be here. Hah! See the look on your face - I'm kidding. What kind of business would I be "
           "running if I killed all my customers? Actually, that would probably be pretty profitable too. Anyway, you looking for chrome or just gonna stare?")
j_intro = jinfo(OPENING, choices=FIRST)
j_greet = jinfo("Anyway, you looking for chrome or just gonna stare?", choices=FIRST, conds=[cond(74, g_met.fid, 0, op=0, val=1.0)])
j_hunter = jinfo("Seen your work too, but looking good isn't part of Caesar's ideals. The burn marks and exposed bolts are on purpose - to show the pain "
    "that comes with becoming part machine, and never forgetting the humanity you've lost. Seems you're a perfect example of that. "
    "Looks like you got the same body exo I got. Was at the dam that first fight too. Lost my legs and one arm. Luckily this machine was here "
    "for when some of us got back - if they cared to drag us back here, which most could care less about, especially with how pissed Caesar was that day. "
    "Most that got back got lashed or crucified. Anyway, how'd an NCR Ranger get all the way through camp without getting flatlined?",
    prompt=PR['HUNTER'], choices=(TJ['NOREDS'], TJ['CAESAR']), conds=HUNTER_HERE)
j_noreds = jinfo("Well then, seems everything ends in blood around here.", prompt=PR['NOREDS'], goodbye=True, conds=[CAESAR_DEAD], act=1)
j_caesar = jinfo("Real funny. I'll give you one chance to leave here and not come back, or we can do this now.", prompt=PR['CAESAR'], choices=(TJ['LEAVE'], TJ['WHO']))
j_leave = silent(PR['LEAVE'])
j_who = jinfo("Who do you think? The same guy the NCR used to get their equipment. Only guy to walk in and out of that place for a hundred years.",
              prompt=PR['WHO'], choices=(TJ['ANSWER'], TJ['BMT']), conds=[SPEECH(69)])
j_whoF = jinfo("Wrong question, choom.", prompt=PR['WHO'], goodbye=True, act=1); j_whoF.set('PNAM', fid(j_who.fid))
j_ans = jinfo("Fine. It was Ulysses that brought everything here, with the help of some robobrains to lift this thing halfway, and then a couple dozen "
              "slaves the rest of the way to the Fort. You'd be surprised how heavy that thing is.", prompt=PR['ANSWER'], goodbye=True, conds=[SPEECH(75)], act=2)
j_ansF = jinfo("You ask too many questions.", prompt=PR['ANSWER'], goodbye=True, act=1); j_ansF.set('PNAM', fid(j_ans.fid))
j_bmt = jinfo("Well, ain't that something. Look, I don't care, kid. You're not buying, then you're leaving. End of story.",
              prompt=PR['BMT'], choices=(TJ['ANSWER'],), conds=[qdone(0x05002FCC)])   # (2.18.22: on to "Didn't answer my question", not the end of the talk)
j_chrome = jinfo("A friend of the Legion is a friend to me. What kinda chrome you looking for?", prompt=PR['CHROME'], goodbye=True,
                 conds=LEGION_FRIEND, chrome=True)
TI = {'INTRO': [j_intro], 'HUNTER': [j_hunter], 'NOREDS': [j_noreds], 'CAESAR': [j_caesar], 'LEAVE': [j_leave],
      'WHO': [j_who, j_whoF], 'ANSWER': [j_ans, j_ansF], 'BMT': [j_bmt], 'CHROME': [j_chrome]}
for k_, t in TJ.items():
    nm = 'FNVVRMCJudasTopic' + k_.capitalize()
    dial_items += [topic(t, nm, PR.get(k_, 'Judas')), Grup(t, 7, TI[k_])]
dial_items[1].items.append(j_greet)   # (GREETING: once he's met you)
# (2.18.8) after Judas names Ulysses, Hunter has his say (FNVR.dll starts it once that talk ends) - then Judas attacks, and
# killing him finishes the quest
T_ROBO = new()
hr = info("Robobrains, huh? Basically slaves themselves. Too bad you weren't NCR - might've been worth something then.", goodbye=True)
dial_items += [topic(T_ROBO, 'FNVVRMCHunterTopicRobo', 'Robobrains'), Grup(T_ROBO, 7, [hr])]

# (2.18.10: neither quest has map markers - you find Judas and Ulysses yourself)
# (2.18.9) after Ripper on the Hill, away from the Fort: Hunter's take on it (FNVR.dll sets FNVVRMCRipperTalk once you've left),
# the Ulysses choices, his chrome discount, and the quest Assassinate the Assassin (kill Ulysses: +50 NCR fame, given by FNVR.dll)
g_rtalk = glob_rec('FNVVRMCRipperTalk')          # 1: the quest is done and you've left the Fort
g_disc = glob_rec('FNVVRMCHunterDiscount')       # 1: half price on Hunter's chrome
g_astart = glob_rec('FNVVRMCAssassinStart')      # 1: start Assassinate the Assassin
ULYSSES, ULYSSES_REF = 0x01003E40, 0x01003E43    # Lonesome Road's Ulysses
LR_END, LR_APOC = 0x01003615, 0x0100BF03         # The End / The Apocalypse
UL_DEAD = cond(84, ULYSSES, 0, op=0x60, val=1.0)
UL_ALIVE = cond(84, ULYSSES, 0, op=0x80, val=1.0)
def qstate(q, v, orflag=False): return ['CTDA', struct.pack('<B3sfHHIIII', 0x01 if orflag else 0, b'\0\0\0', v, 546, 0, q, 0, 0, 0)]
AQ_ID = new()
aq = Rec('QUST', AQ_ID, subs=[['EDID', z('FNVVRMCAssassinateTheAssassin')], ['FULL', z('Assassinate the Assassin')], ['DATA', bytes([0x00, 60, 0, 0]) + f32(0.0)],
    ['INDX', struct.pack('<h', 10)], ['QSDT', b'\x00'], ['CNAM', z("Ulysses has been playing both sides - supplying the Legion's chrome from Big Mountain while working as their assassin. "
        "Hunter says putting him down would cut the Legion off from its chrome for good, and help the NCR a lot.")], ['SCHR', SCHR0],
    ['INDX', struct.pack('<h', 100)], ['QSDT', b'\x01'], ['CNAM', z("Ulysses is dead. The Legion's chrome supply died with him, and the NCR is grateful.")], ['SCHR', SCHR0],
    ['QOBJ', struct.pack('<i', 10)], ['NNAM', z("Kill Ulysses.")]])
T_RA, T_RFRIEND, T_RKILLED, T_RHUNT = new(), new(), new(), new()
P_RA = "Get the answer you wanted?"
P_RFRIEND = "I know Ulysses. He's a friend of mine. Had a bit of a misunderstanding, but we're cool now."
P_RKILLED = "I killed Ulysses already. Put up a good fight, but nothing I couldn't handle."
P_RHUNT = "Looks like it's time to go hunting."
ra = info("All that for 30 caps. Learned quite a bit back there. Mostly that we've got someone playing both sides - this Ulysses guy. "
          "Never seen him before, but I've heard of him. An assassin for the Legion. Could be something to look into; it would help the NCR a lot to put him down. "
          "That centurion must be pretty smart to program that thing to be that brutal. Or it just came that way. Who knows.",
          prompt=P_RA, choices=(T_RFRIEND, T_RKILLED, T_RHUNT))
add_conds(ra, [cond(74, g_rtalk.fid, 0, op=0, val=1.0)])
ra.set('DATA', bytes([0, 0, 0x04, 0]))   # (said once)
rf = info("Cool with a Legion assassin. How convenient. If you want the Legion to lose its chrome for sure, we have to put him down.",
          prompt=P_RFRIEND, choices=(T_RHUNT,) + tuple(TOPICS))
add_conds(rf, [qstate(LR_END, 1.0, True), qstate(LR_APOC, 1.0), UL_ALIVE])   # (you've been through the Divide, and he lives)
rk = info("Good riddance, all of it. At least it's over now. I'll put a good word in for you. I'll even throw in a discount on your chrome - "
          "you'll be the first to get a discount from me. The NCR is pretty stingy on letting chrome go for a good price.",
          prompt=P_RKILLED, choices=tuple(TOPICS))
add_conds(rk, [UL_DEAD]); set_glob(rk, g_disc, 1)
# going hunting: before Lonesome Road it starts Assassinate the Assassin
rh = Rec('INFO', new(), subs=[['DATA', bytes([0, 0, 0x01, 0])], ['QSTI', fid(QST_ID)], ['PNAM', fid(0)],
                              ['TRDT', struct.pack('<IiI B3s I B3s', 0, 50, 0, 1, b'\0\0\0', 0, 1, b'\0\0\0')], ['NAM1', z("Let's go find him, choom.")], ['NAM2', b'\0'], ['NAM3', b'\0'],   # (2.18.22: a line, so FNVR.dll sees it)
                              ['CTDA', cond_is_hunter()],
                              ['SCHR', SCHR0], ['NEXT', b''], ['SCHR', SCHR0], ['RNAM', z(P_RHUNT)], ['ANAM', fid(NPC_ID)]])
add_conds(rh, [UL_ALIVE, qstate(LR_END, 0.0), qstate(LR_APOC, 0.0)]); set_glob(rh, g_astart, 1)
rh2 = Rec('INFO', new(), subs=[['DATA', bytes([0, 0, 0x01, 0])], ['QSTI', fid(QST_ID)], ['PNAM', fid(rh.fid)], ['CTDA', cond_is_hunter()],
                               ['SCHR', SCHR0], ['NEXT', b''], ['SCHR', SCHR0], ['RNAM', z(P_RHUNT)], ['ANAM', fid(NPC_ID)]])
add_conds(rh2, [UL_ALIVE])
dial_items += [topic(T_RA, 'FNVVRMCHunterTopicRipperAnswer', P_RA), Grup(T_RA, 7, [ra]),
               topic(T_RFRIEND, 'FNVVRMCHunterTopicUlyssesFriend', P_RFRIEND), Grup(T_RFRIEND, 7, [rf]),
               topic(T_RKILLED, 'FNVVRMCHunterTopicUlyssesKilled', P_RKILLED), Grup(T_RKILLED, 7, [rk]),
               topic(T_RHUNT, 'FNVVRMCHunterTopicUlyssesHunt', P_RHUNT), Grup(T_RHUNT, 7, [rh, rh2])]
# "Get the answer you wanted?" offered after every one of Hunter's answers (before Goodbye)
for r_ in walk(dial_items):
    if r_.typ == 'INFO' and r_.get('ANAM') == fid(NPC_ID) and any(x[0] == 'TCLT' and x[1] == fid(T_BYE) for x in r_.subs) and r_ is not ra:
        k_ = [i for i, x in enumerate(r_.subs) if x[0] == 'TCLT' and x[1] == fid(T_BYE)][0]
        r_.subs.insert(k_, ['TCLT', fid(T_RA)])

# (2.18.16) Caesar already dead: Hunter joins you without the ears (sets FNVVRMCHunterMate to 4 - FNVR.dll takes no ears for that)
jc = info("You're serious about getting that filth out of the Mojave, huh. It's enough to make me want to come back from retirement "
          "and give you a helping hand. What can stop two chromed out chooms anyway?",
          prompt="Caesar's dead. Want to help me finish off what's left of the Legion?", choices=ALL)
add_conds(jc, [cond(84, CAESAR, 0, op=0x60, val=1.0), cond(74, MATE_ID, 0, op=0, val=0.0)])
set_mate(jc, 4)
for g_ in dial_items:
    if isinstance(g_, Grup) and g_.gtype == 7 and g_.label == T_JOIN:
        g_.items.insert(0, jc); ji.set('PNAM', fid(jc.fid))   # (asked first: no ears needed once he's dead)

# (2.18.22) trading gear by talking: "Let's trade gear." - FNVR.dll opens his inventory once the talk ends (OpenTeammateContainer)
T_TRADE = new()
tr = info("Let's see what you're carrying.", prompt="Let's trade gear.", goodbye=True)
add_conds(tr, [cond(74, MATE_ID, 0, op=0, val=1.0)])
dial_items += [topic(T_TRADE, 'FNVVRMCHunterTopicTrade', "Let's trade gear."), Grup(T_TRADE, 7, [tr])]
for r_ in walk(dial_items):
    if r_.typ == 'INFO' and r_.get('ANAM') == fid(NPC_ID) and any(x[0] == 'TCLT' and x[1] == fid(T_BYE) for x in r_.subs) and r_ is not tr:
        k_ = [i for i, x in enumerate(r_.subs) if x[0] == 'TCLT' and x[1] == fid(T_BYE)][0]
        r_.subs.insert(k_, ['TCLT', fid(T_TRADE)])

# (2.18.26) Hunter's robobrain line inside Judas's conversation (he speaks it as the second speaker) - starting a separate talk
# afterwards never reached you. With Hunter beside you, Judas's Ulysses answer offers it; without him, the answer ends the talk.
T_JROBO = new()
HUNTER_ROBO = "(Hunter) Robobrains, huh? Basically slaves themselves. Too bad you weren't NCR - might've been worth something then."
jr = jinfo("Enough talk.", prompt=HUNTER_ROBO, goodbye=True, conds=HUNTER_HERE)   # (2.18.26: Hunter's line as the choice, like his first one - Judas answers, then the fight)
j_ans.subs = [x for x in j_ans.subs if not (x[0] == 'DATA')]; j_ans.subs.insert(0, ['DATA', bytes([0, 0, 0, 0])])   # (no longer the end of the talk)
j_ans.subs.insert([k for k, x in enumerate(j_ans.subs) if x[0] == 'SCHR'][0], ['TCLT', fid(T_JROBO)])
add_conds(j_ans, HUNTER_HERE)
j_ans2 = jinfo("Fine. It was Ulysses that brought everything here, with the help of some robobrains to lift this thing halfway, and then a couple dozen "
               "slaves the rest of the way to the Fort. You'd be surprised how heavy that thing is.", prompt=PR['ANSWER'], goodbye=True, conds=[SPEECH(75)])
j_ans2.set('PNAM', fid(j_ans.fid)); j_ansF.set('PNAM', fid(j_ans2.fid))
for g_ in dial_items:
    if isinstance(g_, Grup) and g_.gtype == 7 and g_.label == TJ['ANSWER']:
        g_.items.insert(g_.items.index(j_ans) + 1, j_ans2)
dial_items += [topic(T_JROBO, 'FNVVRMCJudasTopicHunterRobo', HUNTER_ROBO), Grup(T_JROBO, 7, [jr])]

# (2.18.29) Ulysses travelling with you: Hunter meets him. FNVR.dll sets FNVVRMCUlyssesTeam to 1 while Ulysses is your teammate.
g_uteam = glob_rec('FNVVRMCUlyssesTeam')
T_UFOUND, T_UVOICE, T_UPLEAD = new(), new(), new()
P_UFOUND = ("Found Ulysses and he's a Courier like me, knew him from before I got shot and forgot everything but getting shot.. "
            "Anyway he's here if you want to talk to him yourself.")
U_LINE = ("Stopped moving chrome after the battle of Hoover Dam, profited from both sides and put the Legion ahead of the Bear. "
            "Killing me solves nothing. I've decided to join the Courier and help him end one side of the madness. Seems I'm on your side now. "
            "What do you say Ranger? Kill an ally of the strongest person this side of the dam.")
P_UPLEAD = ("I know it's not what you want to hear and I get it, but he's survived traveling the Mojave as long as I have. "
            "We need his help against the Legion and anyone else that sees New Vegas and gets any ideas.")
uf = info("So you're the Legion Assassin I've heard so much about. Give me one reason I shouldn't put 30 45s through your skull.",
          prompt=P_UFOUND, choices=(T_UVOICE,))
add_conds(uf, [cond(74, g_uteam.fid, 0, op=0, val=1.0), cond(74, g_rtalk.fid, 0, op=0, val=1.0), UL_ALIVE])
uf.set('DATA', bytes([0, 0, 0x04, 0]))   # (said once)
# (2.18.36) Ulysses says his piece himself (he's the speaker of this answer) - as a 338-letter choice it crashed the game: a choice's
# text has a length limit; spoken lines are split in pieces
P_UVOICE = "(Ulysses) [Let him answer]"
uv = Rec('INFO', new(), subs=[['DATA', bytes([0, 0, 0, 0])], ['QSTI', fid(QST_ID)], ['PNAM', fid(0)]])
for n_, line_ in enumerate(split(U_LINE), 1):
    uv.subs += [['TRDT', struct.pack('<IiI B3s I B3s', 0, 50, 0, n_, b'\0\0\0', 0, 1, b'\0\0\0')], ['NAM1', z(line_)], ['NAM2', b'\0'], ['NAM3', b'\0']]
uv.subs += [['CTDA', cond_is_hunter()], ['TCLT', fid(T_UPLEAD)], ['SCHR', SCHR0], ['NEXT', b''], ['SCHR', SCHR0], ['RNAM', z(P_UVOICE)], ['ANAM', fid(ULYSSES)]]
up = info("Hate to admit he's right. My brothers would be rolling in their graves if they knew I let a Legion Assassin go on his merry way. "
          "The NCR needs all the help it can get at the dam, even if it's you giving a hand. So be it. Might change my mind and shoot you anyway.",
          prompt=P_UPLEAD, choices=tuple(TOPICS))
dial_items += [topic(T_UFOUND, 'FNVVRMCHunterTopicUlyssesHere', P_UFOUND), Grup(T_UFOUND, 7, [uf]),
               topic(T_UVOICE, 'FNVVRMCHunterTopicUlyssesVoice', P_UVOICE), Grup(T_UVOICE, 7, [uv]),
               topic(T_UPLEAD, 'FNVVRMCHunterTopicUlyssesPlead', P_UPLEAD), Grup(T_UPLEAD, 7, [up])]
ra.subs.insert([k for k, x in enumerate(ra.subs) if x[0] == 'TCLT'][0], ['TCLT', fid(T_UFOUND)])   # (one of the answers to "Get the answer you wanted?")
for r_ in walk(dial_items):   # (and among his topics whenever Ulysses is with you)
    if r_.typ == 'INFO' and r_.get('ANAM') == fid(NPC_ID) and r_ not in (uf, uv, up, ra) and any(x[0] == 'TCLT' and x[1] == fid(T_BYE) for x in r_.subs):
        k_ = [i for i, x in enumerate(r_.subs) if x[0] == 'TCLT' and x[1] == fid(T_BYE)][0]
        r_.subs.insert(k_, ['TCLT', fid(T_UFOUND)])

# ---------------------------------------------------------------- write
top = [
    Grup(b'GLOB', 0, [glob, mateg, heartg, fortg, g_start, g_met, g_act, g_rtalk, g_disc, g_astart, g_uteam]),
    Grup(b'ENCH', 0, [ench]),
    Grup(b'ARMO', 0, [arm, hlm]),
    Grup(b'WEAP', 0, [vec]),
    Grup(b'STAT', 0, [adstat]),
    Grup(b'KEYM', 0, [key]),
    Grup(b'MISC', 0, [fear]),
    Grup(b'NOTE', 0, [note]),
    Grup(b'CONT', 0, [fl]),
    Grup(b'NPC_', 0, [npc, jud]),
    Grup(b'CREA', 0, [boba]),
    cell_grp,
    Grup(b'PERK', 0, [perk2]),
    Grup(b'PACK', 0, [fol]),
    Grup(b'QUST', 0, [qst, rq, aq]),
    Grup(b'DIAL', 0, dial_items),
]
nrec = sum(1 for _ in walk(top)) + sum(1 for g in top for _ in [0])
def count(items): return sum(1 + (count(x.items) if isinstance(x, Grup) else 0) for x in items)
hdr = Rec('TES4', 0, subs=[['HEDR', struct.pack('<fiI', 1.34, count(top), nid[0])], ['CNAM', z('FNVVRMC')],
                           ['SNAM', z("Hunter - an NCR veteran ripperdoc at the New Vegas Medical Clinic (FNVVRMC cyberware).")]])
for m in ('FalloutNV.esm', 'LonesomeRoad.esm', 'Kriss.esp', 'HonestHearts.esm', 'DeadMoney.esm', 'OldWorldBlues.esm'):
    hdr.subs += [['MAST', z(m)], ['DATA', bytes(8)]]
open(OUT, 'wb').write(hdr.pack() + b''.join(g.pack() for g in top))
print('wrote', OUT, 'records', count(top), 'next id', hex(nid[0]))
for g in g_info, : pass
