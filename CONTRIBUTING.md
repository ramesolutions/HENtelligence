# Contributing to Hentelligence

First off, thank you for considering contributing to Hentelligence! It's people like you that make this smart farming solution better for everyone.

## 🌟 Ways to Contribute

### 🐛 Reporting Bugs
Found a bug? Help us fix it!

**Before submitting:**
- Check if the issue already exists in [GitHub Issues](https://github.com/yourusername/hentelligence/issues)
- Test with the latest version
- Gather relevant information (hardware, code version, error messages)

**How to submit:**
1. Go to [Issues](https://github.com/yourusername/hentelligence/issues)
2. Click "New Issue"
3. Choose "Bug Report" template
4. Fill in all sections:
   - **Description**: Clear, concise description of the bug
   - **Steps to Reproduce**: Detailed steps to recreate the issue
   - **Expected Behavior**: What should happen
   - **Actual Behavior**: What actually happens
   - **Hardware**: ESP32 model, components used
   - **Software**: Arduino IDE version, library versions
   - **Serial Output**: Copy relevant Serial Monitor output
   - **Screenshots**: If applicable

### 💡 Suggesting Features
Have an idea for improvement?

**Before suggesting:**
- Check existing feature requests
- Consider if it fits the project scope
- Think about implementation complexity

**How to suggest:**
1. Open a [Feature Request issue](https://github.com/yourusername/hentelligence/issues/new)
2. Describe:
   - **Problem**: What problem does this solve?
   - **Solution**: Proposed implementation
   - **Alternatives**: Other approaches considered
   - **Benefits**: Who benefits and how?
   - **Examples**: Similar features in other projects

### 📖 Improving Documentation
Documentation is critical!

**Areas to improve:**
- Fix typos or clarify confusing sections
- Add missing information
- Create tutorials or guides
- Translate documentation
- Add diagrams or photos

**How to contribute:**
1. Fork the repository
2. Edit markdown files in `docs/` folder
3. Submit Pull Request with clear description

### 🧪 Sharing Test Results
Help validate the system!

**What to share:**
- Hardware combinations that work
- Real-world deployment photos
- Performance metrics (accuracy, uptime)
- Edge cases discovered
- Environmental conditions tested

**How to share:**
1. Open a [Discussion](https://github.com/ramesolutions/hentelligence/discussions)
2. Category: "Show and Tell"
3. Include photos, data, and insights

### 🔧 Contributing Code
Ready to code? Awesome!

## 🚀 Getting Started

### Development Setup

1. **Fork the Repository**
   ```bash
   # Click "Fork" button on GitHub
   # Clone your fork
   git clone https://github.com/YOUR-USERNAME/hentelligence.git
   cd hentelligence
   ```

2. **Create a Branch**
   ```bash
   git checkout -b feature/your-feature-name
   # OR
   git checkout -b fix/bug-description
   ```

3. **Set Up Hardware**
   - Connect ESP32 and components as per wiring guide
   - Test baseline functionality before making changes

4. **Install Development Tools**
   - Arduino IDE 2.x
   - Git
   - Text editor (VS Code recommended)

### Development Workflow

1. **Make Changes**
   - Write clean, readable code
   - Add comments for complex logic
   - Follow existing code style

2. **Test Thoroughly**
   - Test on actual hardware
   - Verify all features still work
   - Check Serial Monitor for errors
   - Test edge cases

3. **Commit Changes**
   ```bash
   git add .
   git commit -m "Add: Brief description of changes"
   ```
   
   **Commit Message Format:**
   - `Add: New feature or functionality`
   - `Fix: Bug fix`
   - `Update: Modify existing feature`
   - `Docs: Documentation changes`
   - `Refactor: Code restructuring`
   - `Test: Add or update tests`

4. **Push to Your Fork**
   ```bash
   git push origin feature/your-feature-name
   ```

5. **Create Pull Request**
   - Go to original repository on GitHub
   - Click "New Pull Request"
   - Select your branch
   - Fill in PR template

## 📋 Code Style Guidelines

### Arduino/C++ Code

**Naming Conventions:**
```cpp
// Constants: UPPER_CASE
#define SERVO_PIN 18
const int MAX_DURATION = 60;

// Variables: camelCase
int feedingDuration = 10;
bool lightStatus = false;

// Functions: camelCase
void performFeeding(int duration) { }
void checkScheduledLighting() { }

// Classes: PascalCase
class FeederController { };
```

**Formatting:**
```cpp
// Use spaces, not tabs (2 spaces per indent)
void exampleFunction() {
  if (condition) {
    doSomething();
  } else {
    doSomethingElse();
  }
}

// Add spaces around operators
int result = value1 + value2;

// Comment complex logic
// Calculate rotation time based on angle and speed
int rotationTime = (angle * 1000) / speed;
```

**Comments:**
```cpp
// Single-line comment for brief explanations

/*
  Multi-line comment for:
  - Function documentation
  - Complex algorithm explanation
  - Important notes
*/

// TODO: Description of future work
// FIXME: Description of known issue
```

### Documentation Style

**Markdown:**
- Use headers hierarchically (# → ## → ###)
- Add blank lines between sections
- Use code blocks with language tags
- Include examples where helpful

**README structure:**
1. Title and badges
2. Brief description
3. Features
4. Installation
5. Usage
6. Configuration
7. Examples
8. Troubleshooting
9. Contributing
10. License

## 🧪 Testing Requirements

### Before Submitting PR

**Hardware Testing:**
- [ ] Code compiles without errors or warnings
- [ ] Uploads to ESP32 successfully
- [ ] All features work as expected
- [ ] No new bugs introduced
- [ ] Serial Monitor shows correct output
- [ ] WiFi connects properly
- [ ] Blynk dashboard responds correctly

**Code Quality:**
- [ ] Follows code style guidelines
- [ ] Comments added for complex logic
- [ ] No debugging code left in (Serial.print, delays)
- [ ] Variables have descriptive names
- [ ] Functions are reasonably sized (<100 lines)

**Documentation:**
- [ ] Updated relevant documentation
- [ ] Added comments to new code
- [ ] Updated README if needed
- [ ] Included wiring diagrams if hardware changed

## 📝 Pull Request Process

### PR Checklist

When submitting a Pull Request, ensure:

1. **Title**: Clear, descriptive title
   - Good: "Add ultrasonic feed level sensor support"
   - Bad: "Update code"

2. **Description**: Explain what and why
   ```markdown
   ## Changes Made
   - Added support for HC-SR04 ultrasonic sensor
   - Implemented feed level percentage calculation
   - Added low feed alert to Blynk dashboard
   
   ## Motivation
   Farmers need to know when feed is running low to avoid
   running out unexpectedly.
   
   ## Testing
   Tested with HC-SR04 on GPIO 5/18 for 72 hours.
   Accurate within 2% across multiple fill levels.
   
   ## Screenshots
   [Include dashboard screenshot]
   ```

3. **Link Issues**: Reference related issues
   - "Fixes #123"
   - "Relates to #456"

4. **Request Review**: Tag maintainers if needed

### Review Process

1. **Automated Checks**: Wait for CI/CD to pass
2. **Maintainer Review**: Address feedback
3. **Revisions**: Update code based on comments
4. **Approval**: Merge when approved
5. **Cleanup**: Delete feature branch after merge

### After Merge

- Your contribution will be credited in release notes
- Thank you for making Hentelligence better! 🎉

## 🏗️ Project Structure

Understanding the codebase:

```
hentelligence/
├── hentelligence_blynk/        # Main ESP32 Blynk version
│   └── hentelligence_blynk.ino
├── hentelligence_nano33ble/    # Sound detection module
│   └── hentelligence_nano33ble_digital.ino
├── docs/                        # Documentation
│   ├── BLYNK_SETUP_GUIDE.md
│   ├── WIRING_GUIDE.md
│   └── ...
└── examples/                    # Example projects
```

### Key Files

| File | Purpose | Modify When |
|------|---------|-------------|
| `hentelligence_blynk.ino` | Main ESP32 code | Adding features, fixing bugs |
| `BLYNK_SETUP_GUIDE.md` | Blynk configuration | Changing Blynk widgets |
| `WIRING_GUIDE.md` | Hardware connections | Adding sensors |
| `README.md` | Project overview | Major changes |

## 🎯 Good First Issues

New to the project? Look for issues tagged:
- `good first issue` - Perfect for newcomers
- `help wanted` - We need assistance
- `documentation` - Docs improvements

### Example First Contributions

1. **Add error handling** to servo control
2. **Improve Serial Monitor** output formatting
3. **Add validation** for feeding duration input
4. **Create example** for basic setup
5. **Translate** documentation to another language

## 💬 Communication

### Where to Ask Questions

- **General Questions**: [GitHub Discussions](https://github.com/yourusername/hentelligence/discussions)
- **Bug Reports**: [GitHub Issues](https://github.com/yourusername/hentelligence/issues)
- **Feature Requests**: [GitHub Issues](https://github.com/yourusername/hentelligence/issues)
- **Pull Request Help**: Comment on your PR

### Response Time

- Issues: Within 48 hours
- Pull Requests: Within 1 week
- Discussions: Best effort

## 🏆 Recognition

Contributors are recognized:
- Listed in [CONTRIBUTORS.md](CONTRIBUTORS.md)
- Mentioned in release notes
- Featured in project updates

## 📜 Code of Conduct

### Our Pledge

We pledge to make participation in our project a harassment-free experience for everyone, regardless of:
- Age, body size, disability
- Ethnicity, gender identity
- Level of experience
- Nationality, personal appearance
- Race, religion
- Sexual identity and orientation

### Our Standards

**Positive behavior:**
- Using welcoming and inclusive language
- Being respectful of differing viewpoints
- Gracefully accepting constructive criticism
- Focusing on what is best for the community
- Showing empathy towards others

**Unacceptable behavior:**
- Trolling, insulting/derogatory comments
- Public or private harassment
- Publishing others' private information
- Other conduct which could reasonably be considered inappropriate

### Enforcement

Project maintainers have the right to:
- Remove, edit, or reject contributions
- Ban temporarily or permanently any contributor

## ❓ FAQ

**Q: I found a bug. Should I fix it or report it?**
A: If you can fix it, great! Submit a PR. If not, report it as an issue.

**Q: Can I add a new sensor/feature?**
A: Yes! Open an issue first to discuss, then submit a PR.

**Q: Do I need to test on hardware?**
A: Yes, hardware testing is required for code changes.

**Q: Can I contribute documentation only?**
A: Absolutely! Documentation is equally important.

**Q: How long before my PR is reviewed?**
A: Usually within 1 week. If longer, ping the maintainers.

**Q: Can I work on multiple issues?**
A: Yes, but we recommend starting with one to avoid conflicts.

## 🙏 Thank You!

Every contribution, no matter how small, helps make Hentelligence better for farmers worldwide. We appreciate your time and effort!

---

**Questions?** Open a [Discussion](https://github.com/yourusername/hentelligence/discussions) or email support@hentelligence.com

**Happy Contributing! 🐔✨**
