/*
 * ============================================================
 *   DYNAMIC MEMORY ALLOCATION ON ARDUINO
 *   Project: Member List Manager
 * ============================================================
 * 
 * WHAT THIS PROJECT DOES:
 *   - The system can hold up to 30 members in theory
 *   - But instead of always using memory for 30 members,
 *     we ask the user HOW MANY they actually need
 *   - Then we DYNAMICALLY allocate only that much memory
 *   - This saves precious Arduino RAM (only 2KB on Uno!)
 *
 * KEY CONCEPT - Dynamic Memory:
 *   Normal (static):  String names[30];  <- always uses RAM for 30 slots
 *   Dynamic:          String* names = new String[count]; <- uses RAM only for what you need
 *
 * HOW TO USE IN WOKWI:
 *   1. Paste this code into the sketch editor
 *   2. Click the green "Play" button to start simulation
 *   3. Click on the Serial Monitor (bottom panel) to interact
 *   4. Type your inputs and press Enter
 * ============================================================
 */

// ---- CONSTANTS ----
const int MAX_MEMBERS = 30;   // The maximum our system supports
const int BAUD_RATE   = 9600; // Speed of serial communication (don't change)

// ---- GLOBAL POINTER ----
// A pointer is like an address — it doesn't hold the data itself,
// it holds the LOCATION of the data in memory.
// Right now it points to "nothing" (nullptr).
String* memberNames = nullptr;  // will point to our dynamic array later
int     allocatedCount = 0;     // how many slots we actually allocated

// ============================================================
// setup() runs ONCE when Arduino powers on or resets
// ============================================================
void setup() {
  Serial.begin(BAUD_RATE);   // Start serial so we can print & read text
  delay(500);                // Small pause so serial monitor catches up

  printWelcomeBanner();
  askAndAllocate();
}

// ============================================================
// loop() runs FOREVER after setup() finishes
// ============================================================
void loop() {
  // Show the main menu and respond to user choices
  printMenu();

  int choice = readIntFromSerial();

  switch (choice) {
    case 1: addMember();     break;
    case 2: viewMembers();   break;
    case 3: searchMember();  break;
    case 4: freeAndReset();  break;
    default:
      Serial.println(F("⚠️  Invalid choice! Please enter 1, 2, 3, or 4."));
  }

  Serial.println();  // blank line for readability
}

// ============================================================
// FUNCTION: printWelcomeBanner
// Just prints a nice greeting
// ============================================================
void printWelcomeBanner() {
  Serial.println(F("============================================"));
  Serial.println(F("   WELCOME TO THE ARDUINO MEMBER MANAGER   "));
  Serial.println(F("============================================"));
  Serial.println(F("This program teaches DYNAMIC MEMORY on Arduino."));
  Serial.println(F("Arduino Uno only has 2048 bytes of RAM, so"));
  Serial.println(F("allocating only what we need is very important!"));
  Serial.println();
}

// ============================================================
// FUNCTION: askAndAllocate
// Asks how many members the user wants, then dynamically
// allocates exactly that much memory using 'new'
// ============================================================
void askAndAllocate() {
  Serial.println(F("--------------------------------------------"));
  Serial.println(F("STEP 1: MEMORY ALLOCATION"));
  Serial.println(F("--------------------------------------------"));
  Serial.print(F("This system supports up to "));
  Serial.print(MAX_MEMBERS);
  Serial.println(F(" members."));
  Serial.println(F("But we only allocate what YOU need to save RAM!"));
  Serial.println();
  Serial.print(F("How many members do you want to store? (1 to "));
  Serial.print(MAX_MEMBERS);
  Serial.print(F("): "));

  int count = readIntFromSerial();

  // Validate the input
  if (count < 1 || count > MAX_MEMBERS) {
    Serial.println(F("⚠️  Invalid number! Defaulting to 10 members."));
    count = 10;
  }

  // -------------------------------------------------------
  // THIS IS THE KEY PART: Dynamic Memory Allocation
  // 'new String[count]' asks the OS for memory for exactly
  // 'count' String objects and returns a pointer to it.
  // Compare: String names[30] always takes space for 30.
  // -------------------------------------------------------
  memberNames    = new String[count];  // allocate memory dynamically!
  allocatedCount = count;

  // Initialize all slots to empty
  for (int i = 0; i < allocatedCount; i++) {
    memberNames[i] = "";   // empty string means "slot is free"
  }

  // Show memory info
  Serial.println();
  Serial.println(F("✅  MEMORY ALLOCATED SUCCESSFULLY!"));
  Serial.print(F("   You requested : "));
  Serial.print(count);
  Serial.println(F(" slots"));
  Serial.print(F("   Memory used   : ~"));
  Serial.print(count * sizeof(String));
  Serial.println(F(" bytes for the array structure"));
  Serial.print(F("   Memory saved  : space for "));
  Serial.print(MAX_MEMBERS - count);
  Serial.println(F(" unused slots was NOT allocated 🎉"));
  Serial.println(F("--------------------------------------------"));
  Serial.println();
}

// ============================================================
// FUNCTION: printMenu
// Shows the available options
// ============================================================
void printMenu() {
  Serial.println(F("========== MAIN MENU =========="));
  Serial.print(F("  Slots used: "));
  Serial.print(countUsedSlots());
  Serial.print(F(" / "));
  Serial.println(allocatedCount);
  Serial.println(F("================================"));
  Serial.println(F("  1. Add a member"));
  Serial.println(F("  2. View all members"));
  Serial.println(F("  3. Search for a member"));
  Serial.println(F("  4. Free memory & start over"));
  Serial.println(F("================================"));
  Serial.print(F("Enter your choice (1-4): "));
}

// ============================================================
// FUNCTION: addMember
// Adds a new name to the first available empty slot
// ============================================================
void addMember() {
  Serial.println();
  Serial.println(F("--- ADD MEMBER ---"));

  // Check if we have space
  int freeSlot = findFreeSlot();
  if (freeSlot == -1) {
    Serial.println(F("❌  No more space! All allocated slots are full."));
    Serial.println(F("    (This is why dynamic allocation matters —"));
    Serial.println(F("     you only have as many slots as you asked for!)"));
    return;
  }

  Serial.print(F("Enter name for slot #"));
  Serial.print(freeSlot + 1);
  Serial.print(F(": "));

  String name = readStringFromSerial();

  if (name.length() == 0) {
    Serial.println(F("⚠️  Empty name not allowed!"));
    return;
  }

  memberNames[freeSlot] = name;   // Store in dynamically allocated array

  Serial.print(F("✅  '"));
  Serial.print(name);
  Serial.print(F("' added at slot #"));
  Serial.println(freeSlot + 1);
}

// ============================================================
// FUNCTION: viewMembers
// Prints all members in the dynamically allocated array
// ============================================================
void viewMembers() {
  Serial.println();
  Serial.println(F("--- MEMBER LIST ---"));
  Serial.print(F("Showing all "));
  Serial.print(allocatedCount);
  Serial.println(F(" allocated slots:"));
  Serial.println(F("-------------------"));

  bool anyFound = false;
  for (int i = 0; i < allocatedCount; i++) {
    Serial.print(F("  Slot #"));
    // Pad single-digit numbers for alignment
    if (i + 1 < 10) Serial.print(F("0"));
    Serial.print(i + 1);
    Serial.print(F(":  "));

    if (memberNames[i].length() > 0) {
      Serial.println(memberNames[i]);
      anyFound = true;
    } else {
      Serial.println(F("[ empty ]"));
    }
  }

  if (!anyFound) {
    Serial.println(F("(No members added yet — start by choosing option 1!)"));
  }
  Serial.println(F("-------------------"));
}

// ============================================================
// FUNCTION: searchMember
// Looks for a name in the dynamic array
// ============================================================
void searchMember() {
  Serial.println();
  Serial.println(F("--- SEARCH MEMBER ---"));
  Serial.print(F("Enter name to search: "));

  String query = readStringFromSerial();
  query.trim();

  bool found = false;
  for (int i = 0; i < allocatedCount; i++) {
    // Case-insensitive comparison trick: compare lowercased versions
    String stored = memberNames[i];
    stored.toLowerCase();
    String q = query;
    q.toLowerCase();

    if (stored == q) {
      Serial.print(F("✅  Found '"));
      Serial.print(memberNames[i]);
      Serial.print(F("' at slot #"));
      Serial.println(i + 1);
      found = true;
    }
  }

  if (!found) {
    Serial.print(F("❌  '"));
    Serial.print(query);
    Serial.println(F("' not found in the list."));
  }
}

// ============================================================
// FUNCTION: freeAndReset
// THIS IS THE OTHER KEY PART: 'delete[]' releases the memory
// back to the system — opposite of 'new'
// ============================================================
void freeAndReset() {
  Serial.println();
  Serial.println(F("--- FREE MEMORY & RESET ---"));
  Serial.println(F("Are you sure? This will DELETE all members."));
  Serial.println(F("Type 'yes' to confirm, anything else to cancel: "));

  String confirm = readStringFromSerial();
  confirm.trim();
  confirm.toLowerCase();

  if (confirm != "yes") {
    Serial.println(F("Cancelled. No changes made."));
    return;
  }

  // -------------------------------------------------------
  // 'delete[]' is the OPPOSITE of 'new'
  // It gives the memory back so Arduino can use it for other things.
  // Forgetting to do this causes a "memory leak"!
  // -------------------------------------------------------
  delete[] memberNames;   // free the dynamically allocated array
  memberNames    = nullptr;
  allocatedCount = 0;

  Serial.println(F("🗑️   Memory freed successfully!"));
  Serial.println(F("    No memory leak — we cleaned up properly."));
  Serial.println();

  // Ask to reallocate
  askAndAllocate();
}

// ============================================================
// HELPER: countUsedSlots
// Returns how many slots have a name in them
// ============================================================
int countUsedSlots() {
  int count = 0;
  for (int i = 0; i < allocatedCount; i++) {
    if (memberNames[i].length() > 0) count++;
  }
  return count;
}

// ============================================================
// HELPER: findFreeSlot
// Returns the index of the first empty slot, or -1 if full
// ============================================================
int findFreeSlot() {
  for (int i = 0; i < allocatedCount; i++) {
    if (memberNames[i].length() == 0) return i;
  }
  return -1;
}

// ============================================================
// HELPER: readIntFromSerial
// Waits until the user types a number and presses Enter
// ============================================================
int readIntFromSerial() {
  while (Serial.available() == 0) {
    delay(50);  // wait for input
  }
  int val = Serial.parseInt();
  // Flush leftover characters (like newline)
  while (Serial.available()) Serial.read();
  Serial.println(val);  // echo back what was typed
  return val;
}

// ============================================================
// HELPER: readStringFromSerial
// Waits until the user types text and presses Enter
// ============================================================
String readStringFromSerial() {
  while (Serial.available() == 0) {
    delay(50);
  }
  String val = Serial.readStringUntil('\n');
  val.trim();
  Serial.println(val);  // echo back
  return val;
}
