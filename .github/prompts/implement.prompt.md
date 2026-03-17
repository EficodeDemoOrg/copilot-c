---
agent: Implementer
tools: ['edit', 'search', 'vscode/getProjectSetupInfo', 'execute/runInTerminal', 'execute/runTask', 'search/usages', 'vscode/vscodeAPI', 'read/problems', 'search/changes', 'execute/testFailure', 'todo']
description: "Executes a single, well-defined C implementation task by writing and modifying code"
---
Execute the C implementation task provided by the user.

⚠️ **REQUIRED**: User must attach a task file from `docs/epic_<name>/tasks/`

# PHASE 1: COMPREHENSION & PLANNING

## Step 1: Read Task
Read the entire task file provided via context.

## Step 2: Extract Requirements
Identify from the task:
- Objective (single sentence)
- Files to create (with paths under `src/`, `include/`, `tests/`)
- Files to modify (with paths)
- Verification criteria
- Definition of Done items

## Step 3: Create TODO List
Use #todos tool to create implementation checklist:
```
#todos
- [ ] Read and understand task requirements
- [ ] Create: [file path]
- [ ] Modify: [file path]
- [ ] Run: cmake --build build
- [ ] Run: ctest --test-dir build -V
- [ ] Check memory safety
- [ ] Verify DoD criteria
- [ ] Generate completion report
```

## Step 4: Request Approval
Present to user:
```
📋 TASK COMPREHENSION REPORT
Task: [Task name from file]
Objective: [One sentence from task]

I will:
1. CREATE these files:
   - src/new_module.c
   - include/new_module.h
   - tests/test_new_module.c

2. MODIFY these files:
   - src/main.c (add CLI argument handling)
   - CMakeLists.txt (add new source/test targets)

3. VERIFY by:
   - cmake --build build (zero warnings with -Wall -Wextra)
   - ctest --test-dir build -V (all tests green)
   - [Verification item N]

Ready to proceed? (yes/no/clarify)
```

Wait for user confirmation before proceeding.

# PHASE 2: IMPLEMENTATION

## Step 1: Execute Task Steps
For each step in the task file:
1. Perform the exact operation specified
2. Follow C11 standard and project conventions (WcResult error codes, opaque pointers)
3. Include doxygen comments for all public functions
4. Use safe string handling (`strncpy` with explicit bounds, fixed-size buffers)
5. Update TODO list: check off completed items

## Step 2: Handle Deviations
If you cannot follow an instruction exactly:

### Minor Deviation (proceed with caution):
```
⚠️ MINOR DEVIATION DETECTED
Instruction: [Quote from task]
Issue: [Why it won't work exactly]
Solution: [What you're doing instead]
Impact: Minimal - does not affect other components

Proceeding with adjusted approach...
```

### Major Deviation (STOP):
```
🛑 MAJOR DEVIATION REQUIRED
Instruction: [Quote from task]
Issue: [Why it won't work]
Impact: Would affect [other components/tasks]

Need guidance. Using /ask_advice...
```

# PHASE 3: VERIFICATION

## Step 1: Build the Project
```bash
cd /path/to/copilot-c
cmake --build build
```

If build fails:
1. Fix compilation errors first
2. Address warnings (-Wall -Wextra output)
3. Re-run until clean build

## Step 2: Run Code Quality Checks
```bash
# Format code (auto-fixes)
clang-format -i src/*.c include/*.h tests/test_*.c

# Static analysis
cppcheck --enable=all --suppress=missingIncludeSystem -I include/ src/ tests/
```

If linter/static analysis fails:
1. Fix issues if trivial (formatting, simple style)
2. Document if complex (would change task logic)

## Step 3: Run Tests
```bash
# Run all tests with verbose output
ctest --test-dir build -V

# Or run specific test binary
./build/tests/test_<module_name>
```

Tests should verify:
- ✅ Happy path (successful execution, WC_SUCCESS returned)
- ✅ All error paths (invalid input, NULL pointers, API errors)
- ✅ Input validation edge cases (empty strings, oversized inputs)
- ✅ Memory safety (no leaks, proper _destroy() calls)

## Step 4: Check Definition of Done
For each DoD item in task:
```
✅ [Item]: COMPLETE - [Evidence]
❌ [Item]: INCOMPLETE - [Reason]
⚠️ [Item]: PARTIAL - [What was done, what remains]
```

# PHASE 4: COMPLETION

## Step 1: Final TODO Review
```
#todos
✅ All items should be checked
```

## Step 2: Generate Summary
Produce a brief completion report:
```
✅ TASK COMPLETE

Files Created:
- src/new_module.c
- include/new_module.h
- tests/test_new_module.c

Files Modified:
- CMakeLists.txt

Build: PASS (0 warnings)
Tests: PASS (X/X)
Static Analysis: PASS

Deviations: [None | brief description]
```
