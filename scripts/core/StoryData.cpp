#include "StoryData.h"

namespace omc {

static DialogueNode makeNode(
    const std::string& id,
    std::vector<DialogueLine> lines,
    std::vector<DialogueChoice> choices = {},
    std::string nextNodeId = "",
    std::string onCompleteAction = ""
) {
    DialogueNode n;
    n.id = id;
    n.lines = std::move(lines);
    n.choices = std::move(choices);
    n.nextNodeId = std::move(nextNodeId);
    n.onCompleteAction = std::move(onCompleteAction);
    return n;
}

const std::unordered_map<std::string, DialogueNode>& StoryData::getDialogueNodes() {
    static const std::unordered_map<std::string, DialogueNode> nodes = []() {
        std::unordered_map<std::string, DialogueNode> m;

        auto reg = [&](DialogueNode n) {
            std::string key = n.id;
            m.emplace(std::move(key), std::move(n));
        };

        // --- INTRO & CHAPTER 1 ---
        reg(makeNode("shift_intro", {
            {"ALEX", "alex", "11:00 PM. Rain hasn't let up since sunset."},
            {"ALEX", "alex", "Empty road, humming cooler, buzzing lights... Nothing fancy, just the Night Owl register until 6 AM."},
            {"ALEX", "alex", "Let me check the shift list on the employee corkboard to the right."}
        }));

        reg(makeNode("corkboard_ch1", {
            {"ALEX", "alex", "The manager pinned tonight's checklist here under an old pushpin."},
            {"ALEX", "alex", "'Stock cooler, watch front door, keep back storage locked until delivery. Don't step out into the storm.'"},
            {"ALEX", "alex", "Also a red smudge on the corner of the paper... No, probably just stale ink."}
        }, {}, "", "ACTION_CHECKLIST_READ"));

        reg(makeNode("corkboard_repeat", {
            {"ALEX", "alex", "Same shift checklist pinned to the corkboard. I should keep an eye on the counter and store floor."}
        }));

        reg(makeNode("cooler_ch1_check", {
            {"ALEX", "alex", "Soda, iced coffee, green tea... Wait. Almost a whole row of Spring Water bottles is wiped out, except a single cold one left in the corner."},
            {"ALEX", "alex", "Weird. Nobody buys just one plain bottle in weather like this."}
        }, {}, "", "ACTION_COOLER_CHECKED"));

        reg(makeNode("cooler_repeat", {
            {"ALEX", "alex", "Cold fluorescent hum against fogged glass. The lowest rack still has that condensation pooling beneath the water bottles."}
        }));

        // Customer 1: Arthur Vance (Taxi Driver, Ch 1)
        reg(makeNode("cust_taxi_counter", {
            {"ARTHUR (TAXI)", "taxi", "Evening, kid. Pouring buckets out on Route 9 tonight. Just give me the strong canned coffee and a pack of smokes."},
            {"ALEX", "alex", "Rough night to drive. Want a bag for these?"},
            {"ARTHUR (TAXI)", "taxi", "Nah, pocket's fine. Wait... aren't you the guy who used to work here before the store changed hands? You look dead-on like him."},
            {"ALEX", "alex", "Me? No, sir. Just started here this month. Needed the rent money."},
            {"ARTHUR (TAXI)", "taxi", "Huh. Funny how memory plays tricks in rain like this. Years back, some poor guy got clipped right out past that curb... clerk inside froze up cold."},
            {"ARTHUR (TAXI)", "taxi", "Anyway, keep the change, kid. Stay awake back there."}
        }, {}, "", "ACTION_COMPLETE_CUSTOMER_SALE"));

        // --- CHAPTER 2: THE FIRST VISIT (12:00 AM) ---
        reg(makeNode("mystery_visit_1", {
            {"ALEX", "alex", "Midnight already. Front door barely chimed, and he's already standing right there..."},
            {"STRANGER", "mysterious", "..."},
            {"ALEX", "alex", "Just the single bottle of spring water? That'll be $1.75."},
            {"STRANGER", "mysterious", "You don't recognize the coat, either?"},
            {"STRANGER", "mysterious", "Do you remember me?"}
        }, {
            {"I'm sorry, I don't think we've met.", "mystery_visit_1_denial", ""},
            {"Were you in here earlier tonight?", "mystery_visit_1_ask", ""}
        }));

        reg(makeNode("mystery_visit_1_denial", {
            {"ALEX", "alex", "Sorry, sir. I'm new on the night shift. You must have me mixed up with someone else."},
            {"STRANGER", "mysterious", "Everyone says they're new when the rain washes the asphalt clean."},
            {"STRANGER", "mysterious", "Keep the receipt. Look at the time when I stop coming by."}
        }, {}, "", "ACTION_COMPLETE_MYSTERY_1"));

        reg(makeNode("mystery_visit_1_ask", {
            {"ALEX", "alex", "Did you pass through earlier? I haven't seen you since my shift started."},
            {"STRANGER", "mysterious", "I've been standing outside longer than that."},
            {"STRANGER", "mysterious", "Just the water. Thank you, Alex."}
        }, {}, "", "ACTION_COMPLETE_MYSTERY_1"));

        // Customer 2: Maya Lin (Student, Ch 2)
        reg(makeNode("cust_student_counter", {
            {"MAYA", "student", "Hey! Sorry if I brought half the sidewalk puddle in with me. Instant noodles and an energy drink, please."},
            {"ALEX", "alex", "No worries. Cramming late for finals?"},
            {"MAYA", "student", "Yeah, design thesis due at 8 AM. Hey, random question -- was your friend out front waiting for a ride?"},
            {"ALEX", "alex", "Nobody works here with me at night. Just me."},
            {"MAYA", "student", "Weird... There was a tall guy in a soaking dark raincoat standing right beneath the streetlamp. He didn't even blink when headlights hit him."},
            {"MAYA", "student", "Be safe locking up, okay?"}
        }, {}, "", "ACTION_COMPLETE_CUSTOMER_SALE"));

        // --- CHAPTER 3: THE STRANGE CUSTOMER (01:30 AM) ---
        reg(makeNode("mystery_visit_2", {
            {"ALEX", "alex", "Him again. Wait -- his coat isn't even dripping onto the linoleum anymore."},
            {"STRANGER", "mysterious", "Same bottle."},
            {"STRANGER", "mysterious", "Do you still work here?"},
            {"ALEX", "alex", "What? You saw me here an hour ago."},
            {"STRANGER", "mysterious", "No. Four years ago. And three hours from now."},
            {"STRANGER", "mysterious", "Do you remember that rainy night?"}
        }, {
            {"Stop playing games. Pay for your water and go.", "mystery_visit_2_firm", ""},
            {"What happened on that rainy night?", "mystery_visit_2_press", ""}
        }));

        reg(makeNode("mystery_visit_2_firm", {
            {"ALEX", "alex", "Look, it's late and I'm tired. Just take the water and let me close out."},
            {"STRANGER", "mysterious", "You locked the front latch last time, too. I tapped on the glass, and you turned off the counter lamp."}
        }, {}, "", "ACTION_COMPLETE_MYSTERY_2"));

        reg(makeNode("mystery_visit_2_press", {
            {"ALEX", "alex", "Wait -- what night are you talking about? People keep bringing up some accident outside."},
            {"STRANGER", "mysterious", "My headlights were gone. My chest burned in the gutter water. And the Night Owl sign flickered right behind your shoulder."}
        }, {}, "", "ACTION_COMPLETE_MYSTERY_2"));

        // Customer 3: Mrs. Eleanor Sato (Elderly Tea Customer, Ch 3)
        reg(makeNode("cust_elderly_counter", {
            {"MRS. SATO", "elderly", "Goodness, such thunder tonight. Just my chamomile tea box, dear."},
            {"ALEX", "alex", "Sure thing, Mrs. Sato. Care to step carefully on the porch mat -- it's slick."},
            {"MRS. SATO", "elderly", "Thank you, Alex. You always were polite, even back when you first took this night job years ago."},
            {"ALEX", "alex", "Years ago...? Wait, ma'am, I thought I just started here last week."},
            {"MRS. SATO", "elderly", "Oh, hush, child. Maybe that dreadful night shook your memory. After that poor pedestrian out by the curb... you stopped coming in for so long."},
            {"MRS. SATO", "elderly", "Still, good to see you behind that counter again. Look after yourself."}
        }, {}, "", "ACTION_COMPLETE_CUSTOMER_SALE"));

        // --- CHAPTER 4: THE MISSING FOOTAGE (03:00 AM) ---
        reg(makeNode("mystery_visit_3", {
            {"ALEX", "alex", "My chest goes ice-cold before the bell even rings. It's him again. And he looks... paler under the ceiling tube."},
            {"STRANGER", "mysterious", "One bottle of water. $1.75."},
            {"STRANGER", "mysterious", "Why didn't you help me?"},
            {"ALEX", "alex", "I... wait. What did you just ask me?"},
            {"STRANGER", "mysterious", "Have you forgotten what happened? Check your camera above the register, Alex. Look at who you've been talking to all night."}
        }, {}, "", "ACTION_COMPLETE_MYSTERY_3"));

        reg(makeNode("cctv_missing_reaction", {
            {"ALEX", "alex", "No... No, that's impossible. Look at the timestamps: 12:02 AM, 1:34 AM, 3:01 AM."},
            {"ALEX", "alex", "My hands scan the water bottle every single time. The drawer opens. I speak across the glass."},
            {"ALEX", "alex", "Nobody is standing on the mat. The store is completely empty."}
        }, {}, "", "ACTION_CCTV_MISSING_CONFIRMED"));

        reg(makeNode("locker_find_key", {
            {"ALEX", "alex", "Behind my spare locker shelf... someone taped a brass key beneath an old stained windbreaker."},
            {"ALEX", "alex", "Tag reads: STORAGE #2. I have to see what's locked behind that steel door."}
        }, {}, "", "ACTION_FOUND_STORAGE_KEY"));

        reg(makeNode("locker_empty", {
            {"ALEX", "alex", "Just an empty employee locker smelling faintly of damp ozone and rain."}
        }));

        reg(makeNode("storage_door_locked", {
            {"ALEX", "alex", "Solid steel door. Deadbolt won't budge without a storage key. Maybe inside my employee locker?"}
        }));

        reg(makeNode("storage_door_unlock", {
            {"ALEX", "alex", "The brass key slides smoothly into the rusted cylinder..."},
            {"ALEX", "alex", "Wait -- did something just breathe behind this door? No. Just the draft."}
        }, {}, "", "ACTION_UNLOCK_STORAGE"));

        // --- CHAPTER 5: THE OLD NEWSPAPER (04:30 AM) ---
        reg(makeNode("crate_newspaper_find", {
            {"ALEX", "alex", "Underneath cracked inventory ledgers... a folded clipping from the Millbrook Gazette. November 14, 2019."},
            {"ALEX", "alex", "'UNSOLVED HIT-AND-RUN OUTSIDE NIGHT OWL. Man, 38, found dead beside drainage ditch in torrential rain.'"},
            {"ALEX", "alex", "'Police report states convenience store lights were burning and a witness stood behind the counter, yet no call reached dispatch until 6:10 AM.'"},
            {"ALEX", "alex", "Wait... that couldn't have been me... Could it? There's another shelf further back in this storage room."}
        }, {}, "", "ACTION_FOUND_NEWSPAPER"));

        reg(makeNode("rack_photo_find", {
            {"ALEX", "alex", "Wedged inside a dusty metal tray... an old Polaroid photograph."},
            {"ALEX", "alex", "Same cash register. Same flickering fluorescent light. Same green tiled wall."},
            {"ALEX", "alex", "Written in fading ink on the white border: 'NOV 2019 -- ALEX, NIGHT OWL SHIFT.'"},
            {"ALEX", "alex", "The memories hit like breaking glass... The screech of brakes. The thud against the wet curb. His hand scraping the glass window while I ducked behind this counter in panic."},
            {"ALEX", "alex", "I locked the latch and waited until morning..."}
        }, {}, "", "ACTION_FOUND_PHOTO"));

        // --- CHAPTER 6: THE LAST CUSTOMER (05:50 AM) ---
        reg(makeNode("mystery_visit_final", {
            {"ALEX", "alex", "5:50 AM. The rain hammers the roof like static. The door hangs ajar behind him."},
            {"STRANGER", "mysterious", "One bottle of water."},
            {"STRANGER", "mysterious", "My throat burned from the rainwater that night, too. I only wanted help calling someone."},
            {"STRANGER", "mysterious", "Now do you remember me?"}
        }, {
            {"I remember... I'm so sorry. I left you out there.", "ending_a_confess", "ACTION_PREPARE_ENDING_A"},
            {"No! You're just exhaustion and rain. Get out!", "ending_b_deny", "ACTION_PREPARE_ENDING_B"}
        }));

        reg(makeNode("ending_a_confess", {
            {"ALEX", "alex", "I remember the headlights. I heard you hitting the door... I was terrified and froze. I let you die alone in the dark."},
            {"ALEX", "alex", "I'm so sorry. Whatever happens to me now, I won't hide behind this counter anymore."},
            {"STRANGER", "mysterious", "You finally said it out loud."},
            {"ALEX", "alex", "When I blink, the rainwater on the counter is already dry. He's gone... Picking up the telephone receiver now."}
        }, {}, "", "ACTION_TRIGGER_ENDING_A"));

        reg(makeNode("ending_b_deny", {
            {"ALEX", "alex", "Leave me alone! I don't know you -- I wasn't even here back then! This is just sleep deprivation!"},
            {"STRANGER", "mysterious", "..."},
            {"ALEX", "alex", "He doesn't argue. Doesn't even take the bottle. He turns and fades right through the doorway without a bell chime."},
            {"ALEX", "alex", "Wait... 6:00 AM. My hands won't stop shaking. Let me check the security monitor above the counter..."}
        }, {}, "", "ACTION_WAIT_DENIAL_CCTV"));

        // Ending C door escape choice (available in Ch 6 before final conversation finishes)
        reg(makeNode("front_door_ch6_escape", {
            {"ALEX", "alex", "I can't stay locked inside this box another minute. His silhouette is approaching the sidewalk -- the latch is unlocked."},
            {"ALEX", "alex", "Do I stay behind the counter, or bolt through the front door into the storm?"}
        }, {
            {"Run outside into the rain now!", "escape_confirm", "ACTION_ALLOW_ESCAPE_RUN"},
            {"Stay inside and face what's coming.", "", ""}
        }));

        reg(makeNode("escape_confirm", {
            {"ALEX", "alex", "Forget the register. Forget everything! I'm out of here -- head left down the street toward the road!"}
        }));

        // --- ENVIRONMENTAL PROP & HORROR DIALOGUES ---
        reg(makeNode("prop_snack_early", {
            {"ALEX", "alex", "Rows of potato chips, chocolate bars, and corn snacks. Looks neat enough for the night shift."}
        }));
        reg(makeNode("prop_snack_late", {
            {"ALEX", "alex", "Every single expiration date on these bags reads November 2019... Wait, no -- blinking clears it back to normal. I need air."}
        }));

        reg(makeNode("prop_goods_early", {
            {"ALEX", "alex", "Batteries, umbrellas, travel aspirin, flashlights. Someone already cleared out the cheap umbrellas."}
        }));
        reg(makeNode("prop_goods_late", {
            {"ALEX", "alex", "A dark reflection stares back from the blister packs even though the ceiling tube behind me is off."}
        }));

        reg(makeNode("prop_register_idle", {
            {"ALEX", "alex", "Cash drawer's closed. No customer waiting right now."}
        }));

        reg(makeNode("prop_radio_on", {
            {"ALEX", "alex", "The little FM radio plays quiet late-night jazz between rain bursts."}
        }));
        reg(makeNode("prop_radio_static", {
            {"ALEX", "alex", "Nothing left on the dial except dry white noise... Wait. Underneath the hiss, someone sounds like they're gasping for breath."}
        }));

        reg(makeNode("prop_phone_idle", {
            {"ALEX", "alex", "Store landline. Dial tone hums quietly. Emergency speed-dial 911 is printed on the scratched yellow sticker."}
        }));
        reg(makeNode("prop_phone_silent", {
            {"PHONE RECEIVER", "phone", "...(wet breathing, followed by a distant rain-soaked static click)..."},
            {"ALEX", "alex", "Hello? Who's calling?! ...Nothing. Line went completely dead."}
        }, {}, "", "ACTION_ANSWERED_SILENT_PHONE"));
        reg(makeNode("prop_phone_confess", {
            {"DISPATCH", "phone", "911, what is your emergency?"},
            {"ALEX", "alex", "I'm at Night Owl Convenience on Millbrook Road. I... I need to confess to something that happened outside this store in November 2019."}
        }, {}, "", "ACTION_TRIGGER_ENDING_A"));

        reg(makeNode("prop_clock_inspect", {
            {"ALEX", "alex", "The wall clock ticks heavily through the quiet store. Every minute tonight feels stretched twice as long."}
        }));

        reg(makeNode("prop_door_locked", {
            {"ALEX", "alex", "Rain lashes against the glass door. My shift doesn't end until 6:00 AM."}
        }));

        return m;
    }();
    return nodes;
}

} // namespace omc
