# AI Log - RouteKit CLI

---

## Entry template (copy this for each entry)

### Entry N - YYYY-MM-DD - short title

- **Tool:** Claude / ChatGPT / Gemini
- **What I was working on:**
- **What I asked:**
- **What the AI gave me:**
- **Was it right?** Yes / Partly / No
- **If wrong, how I caught it:**
- **What I did with it:** (used as is, changed it, threw it out, and why)
- **What I learned:**

---

## Entries

### Entry 1 - 2026-11-12 - AI WRONG: said my proposal was not written yet

- **Tool:** Claude
- **What I was working on:** Planning how to start the project.
- **What I asked:** How I should go about the project and whether it had the info on it.
- **What the AI gave me:** A summary of the requirements and a plan. It said my proposal was "only a skeleton with no essay text yet" and that I was behind.
- **Was it right?** Partly. The requirements were right, but the proposal status was wrong. I had already submitted it and my instructor had approved it.
- **If wrong, how I caught it:** I knew I had turned it in. I sent the AI my submitted PDF and the instructor's feedback.
- **What I did with it:** Kept the build plan, ignored the "write the proposal" step. The AI corrected itself after reading the PDF.
- **What I learned:** The AI can be wrong about my own stuff, so I should check what it says against the real thing. Sending it my PDF fixed it right away.

### Entry 2 - 2026-11-12 - Linking my PC folder to the GitHub repo

- **Tool:** Claude
- **What I was working on:** Project setup. I had a folder on my PC and a new GitHub repo with the same files, but they were not connected.
- **What I asked:** To be walked through linking them with git commands.
- **What the AI gave me:** Seven commands with a reason for each: git init -b main, git remote add origin, git fetch origin, git reset origin/main, git branch --set-upstream-to=origin/main, git status.
- **Was it right?** Yes. git status showed "up to date with origin/main" and "working tree clean".
- **If wrong, how I caught it:** n/a
- **What I did with it:** Ran each command myself in PowerShell and pasted the output back to be checked.
- **What I learned:** how to add, commit, and push through the terminal to github

### Entry 3 - 2026-11-12 - Choosing a GUI library

- **Tool:** Claude
- **What I was working on:** My instructor challenged us to add a GUI.
- **What I asked:** How to add a GUI to a C++ program.
- **What the AI gave me:** Three options (raylib + raygui, Dear ImGui, Qt) with setup difficulty for each. It recommended raylib + raygui, and building the core logic first with the terminal menu, then putting the GUI on top.
- **Was it right?** Not verified yet. I have not installed raylib.
- **If wrong, how I caught it:** n/a so far
- **What I did with it:** Chose raylib + raygui and the "core first" order.
- **What I learned:** There is various ways to add gui to a program

### Entry 4 - 2026-11-12 - Compile error: main.cpp not found

- **Tool:** Claude
- **What I was working on:** Compiling the menu skeleton.
- **What I asked:** Why "g++ main.cpp -o ./main" said "No such file or directory".
- **What the AI gave me:** I was in the project folder but main.cpp is inside src, so the command needed the path: g++ -Wall src/main.cpp -o routekit. The second error (main.exe not recognized) only happened because the compile failed.
- **Was it right?** Yes.
- **If wrong, how I caught it:** n/a
- **What I did with it:** Used the path in the compile command.
- **What I learned:** That i tend to overlook things frequently.

### Entry 5 - 2026-11-12 - AI explanation confused me (inRange example)

- **Tool:** Claude
- **What I was working on:** Making getChoice work for any menu size instead of only 1-4.
- **What I asked:** Whether the AI was suggesting a switch case for this, and then whether it wanted me to write an inRange bool function and use it in getChoice.
- **What the AI gave me:** A review list that put "the range is locked to 1-4" right next to "main needs a switch", and then an example function called inRange to show how parameters work.
- **Was it right?** The idea (pass low and high as parameters) was right, but the explanation was misleading. It made me think I had to write a separate inRange function.
- **If wrong, how I caught it:** I asked before writing anything because it did not make sense to me. The AI said the example had muddied things and that the only change was adding two parameters to getChoice.
- **What I did with it:** Did not write inRange. Changed getChoice to getChoice(int low, int high).
- **What I learned:** How to be a bit more thoughtful on using parameters to keep my code more flexible so i dont have to keep changing things around later on.

### Entry 6 - 2026-11-12 - My idea to pass choice into getChoice

- **Tool:** Claude
- **What I was working on:** getChoice. I did not want a second choice variable inside the function when main already had one.
- **What I asked:** To check my version, where I passed choice in as a parameter: getChoice(int choice, int low, int high).
- **What the AI gave me:** It said passing by value makes a copy anyway, so there were still two variables, and that I was passing an uninitialized value (the compiler warned "'choice' is used uninitialized"). It said to use a local variable and let return carry the value back.
- **Was it right?** Yes. The -Wall warning went away after the change.
- **If wrong, how I caught it:** n/a
- **What I did with it:** Removed the parameter and declared choice inside getChoice.
- **What I learned:** Ai is always 1 step ahead....

### Entry 7 - 2026-11-12 - Loop ended after one pass (== !4)

- **Tool:** Claude
- **What I was working on:** The main do-while loop that repeats the menu until Quit.
- **What I asked:** Why my loop with while(choice == !4) was not working.
- **What the AI gave me:** !4 is evaluated first and becomes 0, so the condition was really choice == 0, which is never true. "Not equal" is the single operator !=.
- **Was it right?** Yes. Changing it to != fixed the loop.
- **If wrong, how I caught it:** n/a
- **What I did with it:** Changed the condition to choice != 4.
- **What I learned:** I had the right idea but wrong implementation. i forgot how conditions worked slightly teehee.

### Entry 8 - 2026-11-13 - Typing a letter caused an endless loop

- **Tool:** Claude
- **What I was working on:** Input validation in getChoice.
- **What I asked:** Why typing "a" at the menu made it keep printing the prompt and "Invalid input!" forever.
- **What the AI gave me:** cin goes into a fail state when it cannot read a number, leaves the bad text in the input, and skips every read after that. The fix is cin.clear() and then cin.ignore(1000, '\n'), in that order, checked with cin.fail(). It showed an example using an age variable, not my code.
- **Was it right?** Yes. Tested with 5, a, abc and 2.
- **If wrong, how I caught it:** n/a
- **What I did with it:** Wrote the check into getChoice myself. I used else if so a letter does not print both error messages, and set choice = 0 after a failed read so the loop repeats. The AI pointed out that 0 would break if a menu ever used the range 0-5.
- **What I learned:** how to use cin.fail and when to use it.

### Entry 9 - 2026-12-05 - Picking the web stack (C++ server + webpage)

- **Tool:** Gemini and Claude
- **What I was working on:** My teacher said to go all out and use AI to learn things beyond class, so I wanted people to be able to use RouteKit from a browser and my phone.
- **What I asked:** How to turn RouteKit into something accessible on the web without throwing away my C++.
- **What the AI gave me:** Gemini suggested two single-header libraries, cpp-httplib (a web server inside my C++ program) and nlohmann/json (JSON save files and API data), plus a plain HTML/JS page. Claude test-compiled them on my PC with my g++ and found the build fails with "CreateFile2 has not been declared" unless you add -D_WIN32_WINNT=0x0A00.
- **Was it right?** Partly. The plan worked, but the first build command was missing a required flag.
- **If wrong, how I caught it:** The AI caught it by compiling a test program, not me, so this entry is not counted as an AI-wrong one.
- **What I did with it:** Kept the stack. The flag is in build.sh. The C++ core gets finished first; the website is added after.
- **What I learned:** Some libraries need extra flags to build on Windows, like -D_WIN32_WINNT=0x0A00, so a build command isn't proven until it actually compiles.

### Entry 10 - 2026-12-05 - Inventory::resize() took 4 tries (confusing pseudocode)

- **Tool:** Claude and Gemini (code review), my code
- **What I was working on:** Inventory::resize(), which doubles the dynamic array when it is full.
- **What I asked:** For pseudocode only (no code) and a review of each version I wrote.
- **What the AI gave me:** Pseudocode whose step 1 said "calculate the new capacity by doubling the current capacity" and step 5 said "update capacity". Reviews of each try:
  - Try 1: loops started at i = 1 (skipped product 0), and after delete[] items I set items = nullptr and then wrote into it (crash).
  - Try 2: worked, but I doubled the real capacity before new ran.
  - Try 3: I put the doubled size in a double variable and still allocated with the OLD capacity, so the class would think the array was twice as big as it really was.
  - Try 4: int newCapacity, new Product[newCapacity], copy, delete[] the old array, then update capacity and items. Correct.
- **Was it right?** The steps were right, but step 1 was unclear. "Calculate" did not say to keep the new number in a local variable, so I changed the real capacity member too early.
- **If wrong, how I caught it:** I pointed out that the pseudocode told me to do capacity first. The AI explained that it meant calculating the number into a local variable, not overwriting the member.
- **What I did with it:** Wrote all 4 versions myself; the final one is in src/Inventory.cpp.
- **What I learned:** I need to work out the new size in a local variable first and only change the real capacity after new works. Also my loops starting at i = 1 skipped the first product.

### Entry 11 - 2026-12-05 - AI WRONG: wrong reason why std::swap(*this, temp) fails

- **Tool:** Gemini (caught by cross-checking with Claude)
- **What I was working on:** Inventory copy assignment (operator=) using copy-and-swap.
- **What I asked:** Whether I could write std::swap(this, temp) instead of swapping each member.
- **What the AI gave me:** Gemini said swapping the whole objects (*this and temp) would call the copy assignment operator I was in the middle of writing.
- **Was it right?** Partly. The advice (swap the 4 members one by one) was right, but the reason was wrong. Since C++11, std::swap MOVES, so it would call my move constructor and move assignment (Rule of Five #4 and #5), which were still empty, so the swap would silently do nothing.
- **If wrong, how I caught it:** I had two AIs review the same code. Claude pointed out the mistake in Gemini's reason. I did not catch it alone, so I am noting that honestly.
- **What I did with it:** Wrote 4 separate std::swap lines (items, count, capacity, nextId) with temp's members.
- **What I learned:** std::swap moves things since C++11, so it uses the move constructor and move assignment, not copy. Checking with a second AI caught a wrong reason I would have believed.

### Entry 12 - 2026-12-06 - AI WRONG: resize() pseudocode assumed capacity >= 1 after a move

- **Tool:** Claude and Gemini (scaffold pseudocode)
- **What I was working on:** Inventory move constructor (Inventory&& other) and Inventory::resize().
- **What I asked:** Why the move constructor sets other.count and other.capacity to 0, and what happens if I do not.
- **What the AI gave me:** The earlier resize() pseudocode claimed the constructor guarantees capacity is always at least 1, so it just doubled capacity * 2 without checking for 0.
- **Was it right?** No. After a move, the moved-from Inventory has capacity = 0. Adding a product to it later triggers resize() with 0 * 2 = 0, allocating a 0-size array and writing out of bounds.
- **If wrong, how I caught it:** Questioning why capacity gets set to 0 in the move constructor exposed the contradiction with the resize() pseudocode.
- **What I did with it:** Added a check in Inventory::resize() for capacity <= 0 so newCapacity is never 0 after a move.
- **What I learned:** After a move the old object has capacity 0, so resize() has to handle 0 or it makes a 0 size array. Asking "what if I don't do this?" found a real bug.

### Entry 13 - 2026-12-06 - Machine.cpp Slot constructor error (aggregate initialization)

- **Tool:** Gemini and Claude
- **What I was working on:** Completing Machine::addSlot() and the SnackMachine / DrinkMachine subclasses in src/Machine.cpp.
- **What I asked:** To check my Machine.cpp implementation and help fix the compile error.
- **What the AI gave me:** Building with g++ -std=c++17 reported no matching function for call to Slot::Slot(code, productId, capacity, currentQty) because struct Slot has no custom 4-argument constructor. Gemini and Claude explained to use C++17 curly-brace aggregate initialization: Slot{code, productId, capacity, currentQty}.
- **Was it right?** Yes. Switching parentheses to curly braces fixed the compile error cleanly.
- **If wrong, how I caught it:** n/a
- **What I did with it:** Updated line 64 in src/Machine.cpp to Slot{...}, compiled cleanly, and committed/pushed Machine.cpp.
- **What I learned:** A struct with no constructor gets filled in with curly braces Slot{...}, not parentheses.

### Entry 14 - 2026-12-06 - PullSheet.cpp std::map aggregation and loop nesting

- **Tool:** Gemini and Claude
- **What I was working on:** Implementing generatePullSheet() in src/PullSheet.cpp (aggregating deficits across machines, checking warehouse stock once, and sorting shortages).
- **What I asked:** How std::map<int, PullItem> works, how the key maps to productId, and to review my Step 1 + Step 2 implementation.
- **What the AI gave me:** Generic examples and a two-column key/value table explaining std::map<Key, Value>, then a code review pointing out 3 bugs in my first combined draft: Step 2 was nested inside Step 1's machine loop, result.push_back(item) was inside the else branch (skipping unknown products), and cases/singles were recalculated unguarded after the upc > 0 check.
- **Was it right?** Yes. Moving Step 2 into its own loop over byProduct (with auto& entry), moving result.push_back(item) after the if/else, and removing the duplicate lines made PullSheet.cpp compile cleanly alongside my Step 3 std::sort lambda.
- **If wrong, how I caught it:** n/a
- **What I did with it:** Fixed all 3 bugs in src/PullSheet.cpp, verified a clean build, and committed/pushed.
- **What I learned:** How std::map works with the productId as the key. Also I need to add everything up first and then go through the totals once in a separate loop, not put both steps in one loop.

### Entry 15 - 2026-12-09 - Demo slots silently rejected (quantity over capacity)

- **Tool:** Claude
- **What I was working on:** Setting up realistic demo data for the drink machine in src/main.cpp.
- **What I asked:** Why my drink machine showed Total Deficit 0 and was missing from the pull-sheet.
- **What the AI gave me:** It explained that Machine::addSlot() rejects any slot whose quantity is bigger than its capacity, so my slots with quantity 10 and 20 were never added. It also showed that lowering Fiesta's stock from 15 to 10 would make the pull-sheet show a shortage of 2.
- **Was it right?** Yes. The AI's earlier example had used capacity 20, but my real drink machine holds 6 per slot, so I changed the quantities to 0-6 instead of changing the capacity.
- **If wrong, how I caught it:** n/a
- **What I did with it:** Kept capacity 6 to match my real machine and used quantities 3, 5, 6 and 0. The drink machine now shows Deficit 10 and Priority 15.
- **What I learned:** addSlot() returns a bool, and when I ignored it my slots got rejected without any error. The deficit numbers being off is how it showed up.

### Entry 16 - 2026-12-09 - removeProduct() crashed when removing the last product

- **Tool:** Claude
- **What I was working on:** Writing Inventory::removeProduct(int id) so the demo can delete products instead of only showing presets.
- **What I asked:** Whether my first version of removeProduct() was correct.
- **What the AI gave me:** It tested my function in a separate program by removing the middle, first, last and a missing product. Middle, first and missing worked, but removing the last product caused a segmentation fault. The cause was that I did count-- before calling indexOf(id), so indexOf could no longer see the last product and returned -1, and the loop wrote to items[-1].
- **Was it right?** Yes. My shifting logic was right, only the order was wrong.
- **If wrong, how I caught it:** n/a (my code was wrong, the AI's test caught it)
- **What I did with it:** Changed the order myself: find the index first, shift while i < count - 1, then do count-- last. All 4 tests passed after that.
- **What I learned:** The order matters: find the index first, shift, then count-- last. Testing the first, last and missing cases is what found the crash.

### Entry 17 - 2026-12-09 - Remove Product menu said "removed" but the product was still there

- **Tool:** Claude
- **What I was working on:** The Remove option in the Inventory menu in src/main.cpp.
- **What I asked:** How my main.cpp looked after building the Inventory submenu.
- **What the AI gave me:** It ran the menu with test input and showed that my Remove option only did setStock(0), so it printed "removed" but View still listed the product with stock 0. It also found Inventory.cpp was missing #include <iostream> after I added printInventory(). Later it pointed out my findById() check before removeProduct() was redundant, because removeProduct() already returns false when the ID is not found.
- **Was it right?** Yes.
- **If wrong, how I caught it:** n/a
- **What I did with it:** Added the include, replaced setStock(0) with inventory.removeProduct(id), and simplified it to one if/else on the return value. I kept my cin.fail() check so typing letters asks again instead of looping forever.
- **What I learned:** Printing "removed" doesn't mean it got removed. I have to check what actually changed, like View still showing the product.

### Entry 18 - 2026-12-09 - Pull-sheet ignored which machines I picked

- **Tool:** Claude
- **What I was working on:** The Pull-Sheet menu, where you choose which machines are on today's route.
- **What I asked:** How my machine-selection code looked.
- **What the AI gave me:** It ran my code and showed that picking only machine 1 gave the same pull-sheet as picking all machines. I only counted the IDs in machineCount and never passed them to generatePullSheet(), and generatePullSheet() never used its route parameter (that was the "unused parameter routeMachineIds" warning I had all along). It also pointed out that int* machineArr = new int; leaked memory and that new int[-1] would crash.
- **Was it right?** Yes.
- **If wrong, how I caught it:** n/a
- **What I did with it:** I chose to use a dynamic int array (what we learned in class) instead of a vector. I changed generatePullSheet() to take const int* routeIds and int routeCount, added a check that skips machines not on the route, and added delete[] at the end. The nullptr and negative-count fixes were done later by Claude (see Entry 20).
- **What I learned:** The "unused parameter" warning was pointing at the bug the whole time, so I should actually read my warnings instead of ignoring them.

### Entry 19 - 2026-12-09 - new int[0] is not nullptr (route 0 printed nothing)

- **Tool:** Claude
- **What I was working on:** Making 0 mean "all machines" in the Pull-Sheet menu.
- **What I asked:** To check my Pull-Sheet code again after adding the route filter.
- **What the AI gave me:** It tested 7 inputs. Machine 1, machine 2, both, -1, letters and an unknown ID all worked, but 0 printed an empty pull-sheet. My filter checked if(routeIds != nullptr), but new int[0] still returns a real pointer, so every machine was skipped. The fix is to check if(routeCount > 0) instead.
- **Was it right?** Yes.
- **If wrong, how I caught it:** n/a
- **What I did with it:** Changed the condition to check the count instead of the pointer.
- **What I learned:** new int[0] still gives a real pointer, not nullptr, so I should check the count instead of the pointer.

### Entry 20 - 2026-12-09 - Claude edited main.cpp directly (Pull-Sheet cleanup)

- **Tool:** Claude
- **What I was working on:** Finishing the Pull-Sheet menu in src/main.cpp so it builds with no warnings and the route tests pass.
- **What I asked:** To make the fixes from the review in my main.cpp for me, then to delete the old loop that printed the whole inventory before the main menu.
- **What the AI gave me:** It edited src/main.cpp itself instead of giving me pseudocode. It changed int* machineArr = new int; to nullptr, added a check that rejects a negative machine count before new int[numMachines], removed the machineId > machines.size() check (machine IDs are not positions in the vector, so an ID like 7 could exist with only 3 machines), and deleted the startup inventory loop because Inventory > View already shows it. The route filter in PullSheet.cpp was my own code.
- **Was it right?** Yes. A clean rebuild had 0 errors and 0 warnings. It ran the three route tests: all machines (5 products, Fiesta shortage 2), machine 1 only (3 products) and machine 2 only (3 products), and the numbers matched the slots in main().
- **If wrong, how I caught it:** n/a
- **What I did with it:** Kept the changes. These lines were written by the AI, not me, so I need to be able to explain why each one is there.
- **What I learned:** A machine ID is not the same as its spot in the vector, so checking the ID against machines.size() was wrong. Starting the pointer at nullptr means an early break doesn't leak, and a negative count has to be stopped before new.
