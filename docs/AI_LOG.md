# AI Log - RouteKit CLI

Requirement: 10+ entries, at least 3 where the AI was wrong and I caught and fixed it.

Add an entry the same day it happens. Mark wrong-AI entries with **AI WRONG** in the title.

Progress: 14 / 10 entries, 3 / 3 AI-wrong entries (entries 5 and 10 were confusing AI explanations, not counted as wrong; entry 11 was caught by cross-checking two AIs, not by me alone)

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
- **What I learned:** 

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
- **What I learned:**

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
- **What I learned:**

### Entry 11 - 2026-12-05 - AI WRONG: wrong reason why std::swap(*this, temp) fails

- **Tool:** Gemini (caught by cross-checking with Claude)
- **What I was working on:** Inventory copy assignment (operator=) using copy-and-swap.
- **What I asked:** Whether I could write std::swap(this, temp) instead of swapping each member.
- **What the AI gave me:** Gemini said swapping the whole objects (*this and temp) would call the copy assignment operator I was in the middle of writing.
- **Was it right?** Partly. The advice (swap the 4 members one by one) was right, but the reason was wrong. Since C++11, std::swap MOVES, so it would call my move constructor and move assignment (Rule of Five #4 and #5), which were still empty, so the swap would silently do nothing.
- **If wrong, how I caught it:** I had two AIs review the same code. Claude pointed out the mistake in Gemini's reason. I did not catch it alone, so I am noting that honestly.
- **What I did with it:** Wrote 4 separate std::swap lines (items, count, capacity, nextId) with temp's members.
- **What I learned:**

### Entry 12 - 2026-12-06 - AI WRONG: resize() pseudocode assumed capacity >= 1 after a move

- **Tool:** Claude and Gemini (scaffold pseudocode)
- **What I was working on:** Inventory move constructor (Inventory&& other) and Inventory::resize().
- **What I asked:** Why the move constructor sets other.count and other.capacity to 0, and what happens if I do not.
- **What the AI gave me:** The earlier resize() pseudocode claimed the constructor guarantees capacity is always at least 1, so it just doubled capacity * 2 without checking for 0.
- **Was it right?** No. After a move, the moved-from Inventory has capacity = 0. Adding a product to it later triggers resize() with 0 * 2 = 0, allocating a 0-size array and writing out of bounds.
- **If wrong, how I caught it:** Questioning why capacity gets set to 0 in the move constructor exposed the contradiction with the resize() pseudocode.
- **What I did with it:** Added a check in Inventory::resize() for capacity <= 0 so newCapacity is never 0 after a move.
- **What I learned:**

### Entry 13 - 2026-12-06 - Machine.cpp Slot constructor error (aggregate initialization)

- **Tool:** Gemini and Claude
- **What I was working on:** Completing Machine::addSlot() and the SnackMachine / DrinkMachine subclasses in src/Machine.cpp.
- **What I asked:** To check my Machine.cpp implementation and help fix the compile error.
- **What the AI gave me:** Building with g++ -std=c++17 reported no matching function for call to Slot::Slot(code, productId, capacity, currentQty) because struct Slot has no custom 4-argument constructor. Gemini and Claude explained to use C++17 curly-brace aggregate initialization: Slot{code, productId, capacity, currentQty}.
- **Was it right?** Yes. Switching parentheses to curly braces fixed the compile error cleanly.
- **If wrong, how I caught it:** n/a
- **What I did with it:** Updated line 64 in src/Machine.cpp to Slot{...}, compiled cleanly, and committed/pushed Machine.cpp.
- **What I learned:**

### Entry 14 - 2026-12-06 - PullSheet.cpp std::map aggregation and loop nesting

- **Tool:** Gemini and Claude
- **What I was working on:** Implementing generatePullSheet() in src/PullSheet.cpp (aggregating deficits across machines, checking warehouse stock once, and sorting shortages).
- **What I asked:** How std::map<int, PullItem> works, how the key maps to productId, and to review my Step 1 + Step 2 implementation.
- **What the AI gave me:** Generic examples and a two-column key/value table explaining std::map<Key, Value>, then a code review pointing out 3 bugs in my first combined draft: Step 2 was nested inside Step 1's machine loop, result.push_back(item) was inside the else branch (skipping unknown products), and cases/singles were recalculated unguarded after the upc > 0 check.
- **Was it right?** Yes. Moving Step 2 into its own loop over byProduct (with auto& entry), moving result.push_back(item) after the if/else, and removing the duplicate lines made PullSheet.cpp compile cleanly alongside my Step 3 std::sort lambda.
- **If wrong, how I caught it:** n/a
- **What I did with it:** Fixed all 3 bugs in src/PullSheet.cpp, verified a clean build, and committed/pushed.
- **What I learned:**
