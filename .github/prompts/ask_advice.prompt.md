---
mode: Implementer
description: "Generates a structured request for help when blocked on the current C implementation task"
---
Generate a structured escalation request for the current C implementation blocker.

⚠️ **REQUIRED CONTEXT**: Current task file must be in context

# WORKFLOW

## Step 1: Classify the Issue

Determine issue type:
- 🔴 **BLOCKING**: Cannot proceed at all (e.g., missing dependency, incompatible API)
- 🟡 **DEVIATION**: Can proceed but not as specified (e.g., different memory layout needed)
- 🟠 **AMBIGUITY**: Multiple valid C interpretations (e.g., opaque pointer vs. direct struct)
- 🔵 **SCOPE**: Exceeds task boundaries (e.g., would require changing another module)
- ⚫ **SECURITY**: Potential vulnerability (e.g., buffer overflow risk, unsafe string operation)

## Step 2: Document the Context

Generate this structure:

```markdown
# 🚨 IMPLEMENTER ESCALATION REQUEST

## Task Information
- **Task File**: docs/epic_[name]/tasks/[NN_task_name].md
- **Step Blocked On**: Step [N] of [M]
- **Issue Type**: [BLOCKING|DEVIATION|AMBIGUITY|SCOPE|SECURITY]

## Problem Statement

### What I Was Trying To Do
[Quote exact instruction from task]

### What Actually Happened
[Describe the specific problem]
- Error message (if any): `[exact compiler/linker/runtime error]`
- File involved: `src/[module].c` or `include/[module].h`
- Line number: [if applicable]

## Investigation Performed

### What I Tried
1. [First attempt] → Result: [what happened]
2. [Second attempt] → Result: [what happened]

### What I Discovered
- [Key finding 1, e.g., "libcurl requires different struct layout"]
- [Key finding 2]

## Impact Analysis

### If We Proceed As-Is
- ⚠️ Will break: [what will break]
- ⚠️ Will affect: [downstream tasks or modules]
- ⚠️ Will violate: [which C conventions or project principles]

### If We Don't Resolve
- ❌ Cannot complete: [this task]
- ❌ Will block: [other tasks]

## Proposed Solutions

### Option A: [Title]
- Change: [what to change in C code/structure]
- Pros: [benefits]
- Cons: [drawbacks, e.g., "requires additional malloc/free"]
- Effort: [LOW|MEDIUM|HIGH]

### Option B: [Title]
- Change: [what to change]
- Pros: [benefits]
- Cons: [drawbacks]
- Effort: [LOW|MEDIUM|HIGH]

## Recommendation
I recommend **Option [A|B]** because [reasoning].

## Required Decision
Please either:
1. ✅ Approve Option [A|B]
2. 📝 Provide alternative approach
3. 🔄 Modify task specification
4. ⏭️ Skip this step (with consequences noted)
5. 🛑 Abort task (escalate to Lead Developer)
```

## Step 3: Special Cases

### For Security Issues (buffer overflows, unsafe functions)
Add section:
```markdown
## 🔐 SECURITY CONCERN
- **Vulnerability Type**: [Buffer overflow|Use-after-free|Format string|etc.]
- **Severity**: [LOW|MEDIUM|HIGH|CRITICAL]
- **Attack Vector**: [How it could be triggered]
- **Mitigation Required**: [e.g., "Use strncpy with explicit bound", "Validate input before memcpy"]
- **Unsafe Function Detected**: [e.g., strcpy, sprintf, gets]
- **Safe Replacement**: [e.g., strncpy, snprintf, fgets]
```

### For Build/Linker Errors
Add section:
```markdown
## 🔨 BUILD ERROR DETAILS
- **Error Type**: [Compilation|Linker|CMake|ctest]
- **Full Error Output**:
  ```
  [Paste exact error here]
  ```
- **Affected Files**: [list of files]
- **CMakeLists.txt Changes Needed**: [if any]
```

---
*Awaiting guidance to continue C implementation*
