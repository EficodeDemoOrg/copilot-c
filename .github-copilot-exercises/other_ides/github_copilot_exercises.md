# GitHub Copilot Comprehensive Training Exercises

> **Language variant:** This exercise file targets the **C** version of the
> weather CLI project located in `weather-cli-c/`.
> For the original Python version see `other_ides/github_copilot_exercises.md`.

Welcome to your comprehensive GitHub Copilot training journey! These exercises are designed to progressively learn GitHub Copilot's features starting with foundational concepts and building up to advanced techniques through hands-on practice with our C weather CLI project.

## Important: IDE-Specific Setup

This guide is tailored for various IDEs supporting GitHub Copilot. Key concepts covered:
- Context is added using `@project` and `#file:filename` syntax (or similar depending on your IDE)
- Drag-and-drop files directly into chat for context (in supported IDEs)
- Agent threads are isolated chat sessions with their own context
- Reusable prompts help maintain consistency across threads

## Phase 1: Getting Started with Copilot Basics

### Exercise 1.1: Understanding Your Project with Context

**Welcome to the project!** Before diving into code generation, let's use GitHub Copilot to understand the project you'll be working with.

1. **Project Overview**
   - Open Copilot Chat and select "Ask" mode
   - Ask: `@project Tell me about this C weather CLI project?`
   - Try: `@project /explain Give me a comprehensive overview of this weather application`
   - Request: `@project What are the main features and components I should know about?`

2. **Code Structure Analysis**
   - Ask: `@project How are the C modules organized in this project?`
   - Try: `@project Show me all the error handling patterns used`
   - Request: `@project How are dependencies managed with CMakeLists.txt?`

3. **Development Setup**
   - Ask: `@project What development tools and configurations are recommended for this project?`
   - Request: `@project How do I set up the development environment?`

4. **Running the Project**
   - Ask: `@project What's the best way to run this weather CLI application?`
   - Request: `@project How do I run tests from command line?`

**Learning Goal:** Use project-wide context to get familiar with the project structure, setup, and workflow before starting development.

### Exercise 1.2: First Steps with Code Suggestions and Inline Chat

1. **Explore Auto-Suggestions**
   - Open `src/weather_data.c`
   - Position your cursor at the end of the file and press Enter
   - Type `/* Function to check if weather is considered severe */` and press Enter
   - Watch Copilot suggest a function implementation
   - Try accepting suggestions with `Tab`
   - Practice rejecting suggestions with `Esc`

2. **Practice with Comments**
   - Add this comment: `/* Calculate temperature difference from average for the season */`
   - Let Copilot suggest the implementation
   - Notice how descriptive comments lead to better suggestions

3. **Experiment with Function Names**
   - Start typing `WcResult format_temperature` and see what Copilot suggests
   - Try `bool is_rainy` and observe the different suggestion

4. **Quick Edits with Inline Chat**
   - With `src/weather_data.c` still open, select any function
   - Use the inline chat feature (keyboard shortcut varies by IDE)
   - Try: "Add a doxygen comment to this function"
   - Notice how inline chat allows quick edits without leaving your code

**Learning Goal:** Understand how Copilot uses context and comments to generate relevant C code suggestions.

### Exercise 1.3: Exploring the Suggestion Interface

1. **Navigation Practice**
   - Open `src/config.c`
   - Add a comment: `/* Validate API key format using regex */`
   - Look for suggestion alternatives (method varies by IDE)
   - Accept a suggestion

2. **Partial Acceptance**
   - Start typing a function and accept only part of a suggestion
   - Try modifying the suggestion before accepting it

**Learning Goal:** Master the Copilot interface and keyboard shortcuts in your IDE.

### Exercise 1.4: Introduction to Copilot Chat

1. **Opening Chat**
   - Open Copilot Chat in your IDE
   - Select "Ask" mode if available
   - Open `src/main.c` in your editor
   - Ask: "Explain what this file does"

2. **Basic Chat Questions**
   - Ask: "What are the main components of this weather CLI application?"
   - Try: "How is the weather API integration handled in this project?"
   - Notice how Copilot provides explanations and guidance

**Learning Goal:** Get comfortable with basic Copilot Chat interactions.

### Exercise 1.5: Understanding Available Agents

Different IDEs provide various agent modes. Look for equivalent functionality:

1. **Ask Mode - Questions & Explanations**
   - Use Ask mode (or equivalent)
   - Ask questions about code without making changes
   - Try: "What design patterns are used in this codebase?"
   - Notice how this mode provides explanations and guidance

2. **Edit Mode - Direct Code Changes**
   - Use Edit mode (or equivalent) if available
   - Add files as context
   - Request: "Add input validation to this function"
   - Observe focused code changes to specific files

3. **Agent Mode - Autonomous Coding**
   - Use the most advanced mode available
   - Try: "Create a temperature conversion utility module for this weather project"
   - Notice autonomous planning and execution

4. **Plan Mode - Strategic Planning**
   - Use planning mode if available
   - Try: "Create a plan for adding weather alerts to this application"
   - Focus on implementation planning

**Learning Goal:** Understand available agent types in your IDE for different development tasks.

### Exercise 1.6: Setting Up Project Context

**Why This Matters:** Setting up proper project context helps Copilot understand your project's specific patterns, conventions, and architecture.

1. **Project Analysis**
   - Ask Copilot to analyze your codebase
   - Request identification of:
     - Project architecture and patterns
     - Key conventions and coding styles
     - Important file structures
     - Development workflows

2. **Test Project Context**
   - Ask: "Explain the main architecture of this application"
   - Try: "How would I add a new field to the WeatherData struct?"
   - Request: "What conventions should I follow when adding a new service function?"

**Learning Goal:** Understand how to provide Copilot with better project context for more relevant suggestions.

---

## Phase 2: Mastering Chat Commands

### Exercise 2.1: Basic Commands

1. **Understanding Code**
   - Select the `get_weather()` function in `src/weather_service.c`
   - Use explain functionality: "Explain this code"
   - Try: "How do the service and client modules interact?"

2. **Code Documentation**
   - Select the `WeatherData` struct definition
   - Request documentation: "Generate comprehensive doxygen comments"

3. **Quick Fixes**
   - Create intentional issues (missing headers, wrong names)
   - Request fixes: "Fix the issues in this code"

**Learning Goal:** Master basic commands for common C development tasks.

### Exercise 2.2: Code Generation

1. **Simple Utility Creation**
   - Try: "Create a weather data formatting utility module"
   - Experiment: "Generate a cache manager for this weather CLI"

2. **Structure Creation**
   - Try: "Create a folder structure for weather data providers"
   - Advanced: "Create a complete testing structure"

**Learning Goal:** Learn code generation for components and structures.

### Exercise 2.3: Test Generation

1. **Unit Test Generation**
   - Open `src/weather_data.c`
   - Select the `weather_data_create` function
   - Request: "Generate Unity tests for this function"

2. **Service Testing**
   - Select a function from `src/weather_service.c`
   - Ask: "How would I mock the API client dependencies?"

**Learning Goal:** Understand test generation and strategies.

---

## Phase 3: Context Control and Variables

### Exercise 3.1: Context Management

1. **File Context**
   - Select `src/weather_service.c`
   - Ask: "Analyze the code structure in this file"

2. **Selection Context**
   - Select a function in any C file
   - Ask: "Optimize this code for better performance"

3. **Project Analysis**
   - Ask: "What design patterns are used in this project?"
   - Try: "Show me the data flow in this codebase"

**Learning Goal:** Master context control for precise analysis.

---

## Phase 4: Practical Development Scenarios

### Exercise 4.1: Feature Development

1. **Planning New Features**
   - "I want to add weather alerts. How should I implement this?"
   - "Walk me through adding multiple weather data sources"

2. **Implementation Guidance**
   - Ask: "Show me step-by-step temperature unit conversion"
   - Request code examples for each step

**Learning Goal:** Use Copilot for feature planning and implementation.

### Exercise 4.2: Debugging and Problem Solving

1. **Common Issues**
   - Ask: "What could cause the weather API requests to fail?"
   - Request: "How should I debug API connection issues?"

2. **Error Handling Improvements**
   - Ask: "How can I improve error handling in this application?"
   - Request: "Show me best practices for logging in C applications"

**Learning Goal:** Develop debugging skills with Copilot assistance.

---

## Phase 5: Specialized Reviews

### Exercise 5.1: Security-Focused Reviews

1. **Security Analysis**
   - "Review the configuration handling in src/config.c for security"
   - "What vulnerabilities do you see in the API client?"

2. **Security Improvements**
   - "Provide security improvements for API key handling"

**Learning Goal:** Use Copilot for security-focused reviews.

### Exercise 5.2: Performance and Quality

1. **Performance Analysis**
   - "Analyze the efficiency of weather_service.c"
   - "How can I optimize HTTP requests and JSON parsing?"

2. **Code Quality**
   - "Review code quality in the src directory"
   - "What C coding standards should I implement?"

**Learning Goal:** Understand expert perspectives for code improvement.

---

## Phase 6: Advanced Techniques

### Exercise 6.1: Multi-Model Workflows

If your IDE supports multiple AI models:

1. **Analysis Phase**
   - Use reasoning-focused models for architectural analysis
   - Ask: "What are the implications of adding weather alerts?"

2. **Implementation Phase**
   - Switch to code-generation models
   - Request: "Generate the C code for weather alert functionality"

3. **Documentation Phase**
   - Use fast models for quick documentation
   - Request: "Create documentation for these changes"

**Learning Goal:** Leverage different models for specialized tasks.

### Exercise 6.2: Complex Workflows

1. **Multi-File Projects**
   - Work on implementing weather data persistence
   - Plan the architecture across multiple files
   - Implement step by step

2. **Testing Integration**
   - Create comprehensive test suites
   - Integrate with existing testing framework
   - Ensure proper coverage

**Learning Goal:** Master complex, multi-file development workflows.

---

Happy coding with GitHub Copilot!