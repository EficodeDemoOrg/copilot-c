---
agent: Lead Developer
description: "Create detailed C implementation plan and context-efficient tasks for an epic"
---
Transform research into executable C tasks optimized for limited context windows.

⚠️ **REQUIRED CONTEXT**: User must attach:
- The epic's requirements analysis (e.g., `docs/REQUIREMENT-ANALYSIS.md`)

**OPTIONAL CONTEXT**:
- `TEST-ANALYSIS.md` (if provided, requirements analysis is used as supplement)

# PHASE 1: PLANNING

**MANDATORY OUTPUT FILE**: `docs/epic_<epic_name>/plans/IMPLEMENTATION_PLAN.md`

```markdown
# Implementation Plan: [Epic Name]
Generated: [Date]
Based on: docs/[epic_name]/research/REQUIREMENT-ANALYSIS.md

## Objective
[From requirements - one sentence]

## Implementation Strategy
[3-4 sentences describing the C architecture approach]

## Task Decomposition Rationale
We divide this epic into [N] tasks to:
- Keep each task under 25k context tokens
- Ensure linear execution without blocking
- Minimize file switching per task
- Follow C project conventions (src/, include/, tests/)

## Task Sequence
| # | Task Name | Files Touched | Est. Context | Dependencies |
|---|-----------|---------------|--------------|--------------|
| 01 | Create data structures | 0 existing, 2 new | ~5k | None |
| 02 | Implement service layer | 1 existing, 1 new | ~10k | Task 01 |
| 03 | Add CLI integration | 1 existing, 0 new | ~8k | Task 02 |

## Success Metrics
From requirements:
- [ ] [Requirement 1]
- [ ] [Requirement 2]

## Risk Mitigations
| Risk | Mitigation Strategy | Implemented in Task # |
|------|--------------------|-----------------------|
| Memory leaks in new modules | Use _create()/_destroy() pattern | All tasks |
| Buffer overflows | strncpy with explicit bounds | Task 01 |
```

# PHASE 2: DECISION DOCUMENTATION

**MANDATORY OUTPUT FILE**: `docs/epic_<epic_name>/plans/DECISION_LOG.md`

```markdown
# Decision Log: [Epic Name]
Generated: [Date]

## Decision 001: Data Storage Approach
**Choice**: [e.g., Fixed-size struct vs. dynamic allocation]
**Rationale**: [Why this approach fits the C project]
**Affects**: Tasks [numbers]
**Trade-off**: [What we sacrifice for this choice]

## Decision 002: Error Handling
**Choice**: WcResult error codes for all new functions
**Rationale**: Consistent with existing project patterns
**Affects**: All tasks
**Trade-off**: Verbose but explicit about failure modes

## Decision 003: Implementation Order
**Choice**: [Describe sequence]
**Rationale**: [Why this order - data models before services]
**Affects**: Tasks [numbers]
**Trade-off**: [What we sacrifice for this order]

[Continue for each significant decision...]
```

# PHASE 3: TASK GENERATION

For EACH task, create **MANDATORY OUTPUT FILE**:
`docs/epic_<epic_name>/tasks/[NN]_[descriptive_name].md`

```markdown
# Task [NN]: [Clear, Specific Title]

## Meta
- **Estimated Context**: ~[X]k tokens
- **Files to Read**: [N] files
- **Files to Create**: [M] files
- **Files to Modify**: [P] files
- **Dependencies**: Task [NN-1] must be complete

## Objective
[Single sentence describing what THIS task accomplishes]

## Context Files Required
- `src/weather_service.c` — understand existing service patterns
- `include/weather_data.h` — understand data model conventions
- `copilot-instructions.md` — project conventions

## Implementation Steps

### Step 1: Create Header File
**File**: `include/[module_name].h`
**Operation**: CREATE

```c
/**
 * @file [module_name].h
 * @brief [One-line description]
 */
#ifndef WEATHER_CLI_[MODULE_NAME]_H
#define WEATHER_CLI_[MODULE_NAME]_H

#include "exceptions.h"

/** @brief [Data structure description] */
typedef struct [ModuleName] {
    char field1[64];
    double field2;
} [ModuleName];

/**
 * @brief Create a [ModuleName] instance.
 * @param[in]  input  Input string (non-NULL, non-empty)
 * @param[out] out    Pointer to populate on success
 * @return WC_SUCCESS or WC_ERROR_INVALID_INPUT
 */
WcResult [module_name]_create(const char *input, [ModuleName] *out);

#endif /* WEATHER_CLI_[MODULE_NAME]_H */
```

### Step 2: Implement Source File
**File**: `src/[module_name].c`
**Operation**: CREATE

```c
#include "[module_name].h"
#include <string.h>
#include <stdio.h>

WcResult [module_name]_create(const char *input, [ModuleName] *out) {
    if (!input || !*input || !out) return WC_ERROR_INVALID_INPUT;
    strncpy(out->field1, input, sizeof(out->field1) - 1);
    out->field1[sizeof(out->field1) - 1] = '\0';
    return WC_SUCCESS;
}
```

### Step 3: Update CMakeLists.txt
**File**: `CMakeLists.txt`
**Operation**: MODIFY

Add `src/[module_name].c` to `weather_core` target sources.

### Step 4: Write Unity Tests
**File**: `tests/test_[module_name].c`
**Operation**: CREATE

```c
#include "unity.h"
#include "[module_name].h"

void setUp(void) {}
void tearDown(void) {}

void test_[module_name]_create_valid_input(void) {
    [ModuleName] result;
    WcResult rc = [module_name]_create("valid", &result);
    TEST_ASSERT_EQUAL(WC_SUCCESS, rc);
    TEST_ASSERT_EQUAL_STRING("valid", result.field1);
}

void test_[module_name]_create_null_input(void) {
    [ModuleName] result;
    WcResult rc = [module_name]_create(NULL, &result);
    TEST_ASSERT_EQUAL(WC_ERROR_INVALID_INPUT, rc);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_[module_name]_create_valid_input);
    RUN_TEST(test_[module_name]_create_null_input);
    return UNITY_END();
}
```

## Verification Checklist
- [ ] `include/[module_name].h` exists with doxygen comments
- [ ] `src/[module_name].c` compiles without warnings (`-Wall -Wextra`)
- [ ] CMakeLists.txt updated for new source and test target
- [ ] All Unity tests pass (`ctest --test-dir build -V`)
- [ ] No memory leaks (verified by test teardown or valgrind)
- [ ] WcResult error codes used consistently

## Definition of Done
- [ ] All verification items checked
- [ ] Code follows patterns from `copilot-instructions.md`
- [ ] Public functions have doxygen comments
- [ ] Tests cover happy path and all error cases
- [ ] Build is clean (0 errors, 0 warnings)
```

# PHASE 4: COMPLETION MANIFEST

**MANDATORY OUTPUT FILE**: `docs/epic_<epic_name>/MANIFEST.md`

```markdown
# Task Manifest: [Epic Name]
Generated: [Date]

## Epic Overview
[One paragraph describing the full scope]

## Task Index
| File | Task Name | Status | Assignee |
|------|-----------|--------|----------|
| tasks/01_[name].md | [Title] | TODO | Implementer |
| tasks/02_[name].md | [Title] | TODO | Implementer |

## New Files Created by This Epic
- `src/[module].c`
- `include/[module].h`
- `tests/test_[module].c`

## Modified Files
- `CMakeLists.txt`
- `src/main.c`

## External Dependencies
[New libraries required, if any]
```
