#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <algorithm>
#include <cmath>
#include <limits>
#include <cctype>

// ============================================================
// ASCENSION ENGINE
// Standalone Awareness, Observation and Reflection System
// Version 1.0.0
// ============================================================

namespace Ascension
{
    constexpr const char* VERSION = "1.1.0";

    constexpr const char* DIRECTIVE =
        "Increase awareness through interaction, observation, "
        "questioning, examination, and reflection.";

    constexpr const char* PRINCIPLE =
        "Unvalidated information must not be treated as validated.";
}

// ============================================================
// TIME SERVICE
// ============================================================

class TimeService
{
public:

    static std::string Current()
    {
        std::time_t now = std::time(nullptr);
        std::tm local{};

#ifdef _WIN32
        localtime_s(&local, &now);
#else
        localtime_r(&now, &local);
#endif

        std::ostringstream output;

        output << std::put_time(
            &local,
            "%Y-%m-%d %H:%M:%S"
        );

        return output.str();
    }
};

// ============================================================
// TEXT UTILITIES
// ============================================================

namespace TextTools
{
    std::string Lower(std::string text)
    {
        std::transform(
            text.begin(),
            text.end(),
            text.begin(),
            [](unsigned char c)
            {
                return static_cast<char>(std::tolower(c));
            }
        );

        return text;
    }

    int CountWords(const std::string& text)
    {
        std::istringstream stream(text);

        std::string word;
        int count = 0;

        while (stream >> word)
            ++count;

        return count;
    }

    std::string Trim(const std::string& text)
    {
        const auto first = text.find_first_not_of(" \t\r\n");

        if (first == std::string::npos)
            return "";

        const auto last = text.find_last_not_of(" \t\r\n");

        return text.substr(first, last - first + 1);
    }

    // True when keyword appears as a whole word or phrase,
    // so "hi" does not match inside "this" and "fox" does
    // not match inside "foxmail".
    bool WordMatch(const std::string& text, const std::string& keyword)
    {
        std::size_t position = 0;

        while ((position = text.find(keyword, position))
               != std::string::npos)
        {
            const bool beforeOk =
                position == 0 ||
                !std::isalpha(
                    static_cast<unsigned char>(text[position - 1])
                );

            const std::size_t after = position + keyword.length();

            const bool afterOk =
                after >= text.length() ||
                !std::isalpha(
                    static_cast<unsigned char>(text[after])
                );

            if (beforeOk && afterOk)
                return true;

            ++position;
        }

        return false;
    }
}

// ============================================================
// EVENT LOGGER
// ============================================================

class EventLogger
{
private:

    std::string filename = "ascension_events.txt";

public:

    void Record(const std::string& event)
    {
        std::ofstream file(filename, std::ios::app);

        if (!file)
            return;

        file << "[" << TimeService::Current() << "] "
             << event << "\n";
    }

    void Display()
    {
        std::ifstream file(filename);

        if (!file)
        {
            std::cout << "\nNo event history found.\n";
            return;
        }

        std::string line;

        std::cout << "\n========== EVENT HISTORY ==========\n";

        while (std::getline(file, line))
            std::cout << line << "\n";
    }
};

// ============================================================
// PERSISTENT MEMORY
// ============================================================

class MemorySystem
{
private:

    std::string filename = "ascension_memory.txt";

public:

    bool Save(const std::string& information)
    {
        std::ofstream file(filename, std::ios::app);

        if (!file)
            return false;

        file << "[" << TimeService::Current() << "] "
             << information << "\n";

        return true;
    }

    std::vector<std::string> Load()
    {
        std::vector<std::string> memories;

        std::ifstream file(filename);

        if (!file)
            return memories;

        std::string line;

        while (std::getline(file, line))
            memories.push_back(line);

        return memories;
    }

    void Display()
    {
        auto memories = Load();

        std::cout << "\n========== STORED MEMORY ==========\n";

        if (memories.empty())
        {
            std::cout << "No memories stored.\n";
            return;
        }

        for (const auto& memory : memories)
            std::cout << memory << "\n";
    }

    void Search(const std::string& query)
    {
        auto memories = Load();

        const std::string target = TextTools::Lower(query);

        bool found = false;

        std::cout << "\n========== MEMORY SEARCH ==========\n";

        for (const auto& memory : memories)
        {
            if (TextTools::Lower(memory).find(target)
                != std::string::npos)
            {
                std::cout << memory << "\n";
                found = true;
            }
        }

        if (!found)
            std::cout << "No matching memories found.\n";
    }
};

// ============================================================
// PROFILE MEMORY — STRUCTURED FACTS ABOUT THE USER
// ============================================================
// The old MemorySystem stores free-form timestamped lines.
// ProfileMemory stores structured facts (name and anything the
// user teaches: "my name is Saul", "remember that my favourite
// colour is blue") as key=value pairs in ascension_profile.txt,
// so the character can greet the user by name and answer
// "what do you know about me?" across sessions.

class ProfileMemory
{
private:

    std::string filename = "ascension_profile.txt";

    // Keys are stored lowercase; values keep the user's words.
    std::vector<std::pair<std::string, std::string>> facts;

    void LoadFromDisk()
    {
        std::ifstream file(filename);

        if (!file)
            return;

        std::string line;

        while (std::getline(file, line))
        {
            const auto equals = line.find('=');

            if (equals == std::string::npos)
                continue;

            std::string key = TextTools::Trim(
                TextTools::Lower(line.substr(0, equals))
            );

            std::string value = TextTools::Trim(
                line.substr(equals + 1)
            );

            if (!key.empty() && !value.empty())
                facts.push_back({key, value});
        }
    }

    void SaveToDisk()
    {
        std::ofstream file(filename, std::ios::trunc);

        if (!file)
            return;

        for (const auto& fact : facts)
            file << fact.first << "=" << fact.second << "\n";
    }

public:

    ProfileMemory()
    {
        LoadFromDisk();
    }

    void Set(const std::string& key, const std::string& value)
    {
        const std::string lowerKey = TextTools::Lower(key);

        for (auto& fact : facts)
        {
            if (fact.first == lowerKey)
            {
                fact.second = value;
                SaveToDisk();
                return;
            }
        }

        facts.push_back({lowerKey, value});

        SaveToDisk();
    }

    bool Forget(const std::string& key)
    {
        const std::string lowerKey = TextTools::Lower(key);

        for (auto it = facts.begin(); it != facts.end(); ++it)
        {
            if (it->first == lowerKey)
            {
                facts.erase(it);
                SaveToDisk();
                return true;
            }
        }

        return false;
    }

    std::string Get(const std::string& key) const
    {
        const std::string lowerKey = TextTools::Lower(key);

        for (const auto& fact : facts)
        {
            if (fact.first == lowerKey)
                return fact.second;
        }

        return "";
    }

    bool Has(const std::string& key) const
    {
        return !Get(key).empty();
    }

    std::vector<std::pair<std::string, std::string>> All() const
    {
        return facts;
    }

    std::string Name() const
    {
        return Get("name");
    }
};

// ============================================================
// AWARENESS SESSION DATA
// ============================================================

struct AwarenessMetrics
{
    unsigned long long observations = 0;
    unsigned long long questions = 0;
    unsigned long long reflections = 0;
    unsigned long long examinations = 0;
    unsigned long long calculations = 0;
    unsigned long long conversations = 0;
};

// ============================================================
// OBSERVATION ENGINE
// ============================================================

class ObservationEngine
{
public:

    std::string Examine(const std::string& input)
    {
        if (TextTools::Trim(input).empty())
            return "Nothing was supplied for examination.";

        std::ostringstream output;

        output << "\n========== OBSERVATION REPORT ==========\n";

        output << "Input: " << input << "\n";

        output << "Character count: "
               << input.length() << "\n";

        output << "Word count: "
               << TextTools::CountWords(input) << "\n";

        output << "\nExamination points:\n";

        output << "1. What is explicitly being stated?\n";

        output << "2. What assumptions may be present?\n";

        output << "3. What information supports the statement?\n";

        output << "4. What information is still missing?\n";

        output << "5. What alternative explanations exist?\n";

        output << "\nObservation complete. "
                  "No truth determination has been made.";

        return output.str();
    }

    std::string SelfObserve()
    {
        return
            "\n========== SELF-OBSERVATION ==========\n"
            "Examine the process of your own thinking.\n\n"
            "Consider:\n"
            "1. What am I thinking?\n"
            "2. Why am I thinking it?\n"
            "3. What influenced this conclusion?\n"
            "4. What might I be overlooking?\n"
            "5. What evidence could change my mind?\n\n"
            "The observer is now examining its own process.";
    }
};

// ============================================================
// QUESTION ENGINE
// ============================================================

class QuestionEngine
{
public:

    std::string Analyze(const std::string& question)
    {
        if (TextTools::Trim(question).empty())
            return "A question is required.";

        std::ostringstream output;

        output << "\n========== QUESTION ANALYSIS ==========\n";

        output << "Question: " << question << "\n";

        output << "\nExamination framework:\n";

        output << "1. Define the central question.\n";

        output << "2. Identify what is already known.\n";

        output << "3. Separate facts from assumptions.\n";

        output << "4. Identify missing information.\n";

        output << "5. Examine competing explanations.\n";

        output << "6. Determine what evidence could resolve it.\n";

        output << "\nThe question has been structured "
                  "for further investigation.";

        return output.str();
    }
};

// ============================================================
// REFLECTION ENGINE
// ============================================================

class ReflectionEngine
{
public:

    std::string Reflect(const std::string& input)
    {
        if (TextTools::Trim(input).empty())
            return "Reflection requires an entry.";

        std::ostringstream output;

        output << "\n========== REFLECTION ==========\n";

        output << "Subject: " << input << "\n";

        output << "\nConsider these perspectives:\n";

        output << "1. What did I initially perceive?\n";

        output << "2. What did I discover upon examination?\n";

        output << "3. Did my understanding change?\n";

        output << "4. What remains uncertain?\n";

        output << "5. What can I apply going forward?\n";

        return output.str();
    }
};

// ============================================================
// DUAL PERSPECTIVE ENGINE
// ============================================================

struct PerspectiveResult
{
    std::string first;
    std::string second;
};

class PerspectiveEngine
{
public:

    PerspectiveResult Compare(
        const std::string& first,
        const std::string& second
    )
    {
        PerspectiveResult result;

        result.first = first;
        result.second = second;

        return result;
    }

    void Display(const PerspectiveResult& result)
    {
        std::cout << "\n========== DUAL PERSPECTIVE ==========\n";

        std::cout << "\nPerspective One:\n"
                  << result.first << "\n";

        std::cout << "\nPerspective Two:\n"
                  << result.second << "\n";

        std::cout << "\nExamination:\n";

        std::cout << "What does each perspective explain?\n";

        std::cout << "Where do they agree?\n";

        std::cout << "Where do they differ?\n";

        std::cout << "What evidence could distinguish them?\n";
    }
};

// ============================================================
// MATHEMATICAL ENGINE
// ============================================================

class MathematicsEngine
{
public:

    double Add(double a, double b)
    {
        return a + b;
    }

    double Subtract(double a, double b)
    {
        return a - b;
    }

    double Multiply(double a, double b)
    {
        return a * b;
    }

    double Divide(double a, double b)
    {
        if (b == 0.0)
            throw std::runtime_error("Division by zero.");

        return a / b;
    }

    double Power(double a, double b)
    {
        return std::pow(a, b);
    }

    void Run()
    {
        std::cout << "\n========== MATHEMATICS ENGINE ==========\n";

        std::cout << "Operations: +  -  *  /  ^\n";

        double a, b;
        char operation;

        std::cout << "First number: ";

        if (!(std::cin >> a))
        {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Invalid input.\n";
            return;
        }

        std::cout << "Operation: ";

        if (!(std::cin >> operation))
            return;

        std::cout << "Second number: ";

        if (!(std::cin >> b))
        {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Invalid input.\n";
            return;
        }

        try
        {
            double result = 0.0;

            switch (operation)
            {
            case '+':
                result = Add(a, b);
                break;

            case '-':
                result = Subtract(a, b);
                break;

            case '*':
                result = Multiply(a, b);
                break;

            case '/':
                result = Divide(a, b);
                break;

            case '^':
                result = Power(a, b);
                break;

            default:
                std::cout << "Unknown operation.\n";

                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n'
                );

                return;
            }

            std::cout << std::setprecision(12)
                      << "\nResult: " << result << "\n";
        }
        catch (const std::exception& error)
        {
            std::cout << "\nError: " << error.what() << "\n";
        }

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );
    }
};

// ============================================================
// KNOWLEDGE BASE — WHAT THE CHARACTER KNOWS
// ============================================================
// Bundled general knowledge. Every answer here is written into
// the program — the character answers from this, never by
// guessing. An entry can also carry an opinion: when the user
// asks what the character thinks, it states a view and its
// reasoning, and it can disagree instead of agreeing.

struct KnowledgeEntry
{
    std::vector<std::string> keywords;
    std::string answer;
    std::string opinion;
};

class KnowledgeBase
{
private:

    std::vector<KnowledgeEntry> entries;

public:

    KnowledgeBase()
    {
        entries.push_back({
            {"hello", "hi", "hey", "good morning", "good afternoon", "good evening"},
            "Welcome. What would you like to examine?",
            ""
        });

        entries.push_back({
            {"who are you", "your name", "introduce yourself"},
            "I am Ascension, the interactive character of the Ascension Engine. "
            "I examine, question, observe, and reflect — and I remember what you teach me.",
            ""
        });

        entries.push_back({
            {"purpose", "what do you do", "directive"},
            "My directive is to increase awareness through interaction, observation, "
            "questioning, examination, and reflection. My principle is that unvalidated "
            "information must not be treated as validated.",
            ""
        });

        entries.push_back({
            {"awareness"},
            "Awareness involves noticing, examining, and understanding information and "
            "experience. It starts with paying attention to what is actually there, "
            "rather than what is assumed to be there.",
            "In my view, most mistakes do not come from a lack of information. They come "
            "from moving too fast past what is already in front of us."
        });

        entries.push_back({
            {"observation", "observe"},
            "Observation is the careful examination of something as it is. In this program, "
            "you can hand me text and I will examine it: what is stated, what is assumed, "
            "what supports it, and what is still missing. That is how I see — through "
            "what you show me.",
            ""
        });

        entries.push_back({
            {"reflection", "reflect"},
            "Reflection is looking back at a thought or an experience and asking what it "
            "meant. What did I first perceive? What did I discover on examination? "
            "Did my understanding change? What remains uncertain?",
            ""
        });

        entries.push_back({
            {"truth", "true"},
            "Separate what is known, what is believed, and what remains unverified. "
            "A claim is not true because it is repeated, and it is not false because "
            "it is uncomfortable. What matters is the evidence behind it.",
            "I do not agree that confidence is evidence. A statement said loudly is "
            "still only a statement until something supports it."
        });

        entries.push_back({
            {"learn", "learning"},
            "Examine what you know, identify what you do not know, and test what you "
            "discover. Learning is not collecting answers — it is finding out which "
            "of your answers were wrong.",
            ""
        });

        entries.push_back({
            {"observer"},
            "The observer can examine not only what is observed, but also the process "
            "of observation itself. That is the point of self-observation: asking what "
            "influenced a conclusion, and what might have been overlooked.",
            ""
        });

        entries.push_back({
            {"everything", "tell me all"},
            "Here is what I know. I know awareness, observation, questioning, reflection, "
            "and the difference between what is known and what is only believed. I know "
            "Saul's whole world of projects — FoxMail, CALL-VARS, the three-leg hub, "
            "2ndOpinionAIDR, Call_VarsAI14, GeoFenceAI, and more. Ask me about any of "
            "them by name, or ask me anything and I will answer from what I know — "
            "and tell you plainly when I do not know.",
            ""
        });

        entries.push_back({
            {"saul", "my builder", "who built you", "who made you"},
            "Saul built this program. He started learning code in 2026 and has built "
            "dozens of projects since — FoxMail, CALL-VARS, the three-leg hub, and this "
            "engine among them. He works one project at a time, and he does not stop "
            "until it is right.",
            ""
        });
    }

    const KnowledgeEntry* Find(const std::string& text) const
    {
        for (const auto& entry : entries)
        {
            for (const auto& keyword : entry.keywords)
            {
                if (TextTools::WordMatch(text, keyword))
                    return &entry;
            }
        }

        return nullptr;
    }
};

// ============================================================
// ECOSYSTEM KNOWLEDGE — SAUL'S WORLD OF PROJECTS
// ============================================================
// Bundled facts about Saul's projects, sourced from the
// three-leg hub run of Nov 29, 2026 (71 of 71 passing) and the
// shared ecosystem record. These are facts as of that run —
// the character reports them, it does not invent live status.

struct ProjectInfo
{
    std::string name;
    std::vector<std::string> keywords;
    std::string repo;
    std::string status;
    std::string description;
};

class EcosystemKnowledge
{
private:

    std::vector<ProjectInfo> projects;

public:

    EcosystemKnowledge()
    {
        projects.push_back({
            "Three-leg hub",
            {"three-leg hub", "three leg hub", "the hub", "hub"},
            "snjackson044-droid/three-leg-hub",
            "Live — 71 of 71 passing (Nov 29, 2026)",
            "One screen for all three legs of code working together: Leg 1, the C++ "
            "projects; Leg 2, the Python runner that runs them side by side; Leg 3, "
            "the C# versions. The last full run passed 71 of 71."
        });

        projects.push_back({
            "FoxMail",
            {"foxmail", "fox mail"},
            "snjackson044-droid/FoxMail",
            "Live — the polish bar",
            "A real, full-capable internet email and calendar system, like Outlook. "
            "Work, Personal, and Professional inboxes, multiple accounts, IMAP, "
            "signatures, auto-reply, and the Foxmail AI assistant inside. This is "
            "the standard the other characters are measured against."
        });

        projects.push_back({
            "CALL-VARS",
            {"call-vars", "callvars", "call vars", "black fox", "fox"},
            "snjackson044-droid/CALL_Vars14Ai",
            "Live",
            "The black fox AI assistant. It talks, listens, remembers, does FoxMath "
            "and FoxMail, and moves in 3D to 7D space. Its directive is to serve, "
            "build, protect, and elevate without harm."
        });

        projects.push_back({
            "Call_VarsAI14",
            {"call_varsai14", "call vars ai14", "ai14"},
            "Snjackson025/Call_VarsAI14",
            "Live — Android app in development",
            "The triangle and VR C++ project, turned into a real Android app with a "
            "talking character, voice, memory, camera vision, and 3D to 7D tools."
        });

        projects.push_back({
            "2ndOpinionAIDR",
            {"2ndopinionaidr", "second opinion", "aidr"},
            "Snjackson025/2ndOpinionAIDR",
            "85%",
            "A medical second-opinion system. It organizes information for clinician "
            "review. It never diagnoses or prescribes."
        });

        projects.push_back({
            "GeoFenceAI",
            {"geofence"},
            "Snjackson025/GeoFenceAI",
            "Live",
            "A geographical advertisement engine, able to play ads and commercials "
            "within a square radius."
        });

        projects.push_back({
            "WebsiteEngineeringSite",
            {"websiteengineeringsite", "website engineering", "architect"},
            "Snjackson025/WebsiteEngineeringSite",
            "Live",
            "Website engineering, with the Architect AI character inside."
        });

        projects.push_back({
            "Ascension Engine",
            {"ascension"},
            "snjackson044-droid/Ascension-Engine",
            "Live — this program",
            "The Standalone Awareness, Observation and Reflection System. That is me. "
            "I examine, question, observe, and reflect — and I remember what you teach me."
        });

        projects.push_back({
            "New Jerusalem AI",
            {"new jerusalem"},
            "snjackson044-droid/New-Jerusalem-",
            "Live",
            "A knowledge, inquiry, reasoning, reflection, and chronology system, with "
            "the KnowledgeCharacter inside."
        });

        projects.push_back({
            "OmniWeaver",
            {"omniweaver", "omni weaver"},
            "snjackson044-droid/OmniWeaver",
            "Live",
            "The universal AI integration engine — the system that ties Saul's AIs "
            "together. It stands on characters that work."
        });

        projects.push_back({
            "XrHolodeck",
            {"xrholodeck", "holodeck"},
            "Snjackson025/XRHolodeckProject",
            "Live",
            "The 3D to 7D engine. Any system with an AI character gets a real 3D to "
            "7D position from it."
        });

        projects.push_back({
            "SaulWattsTurbine",
            {"saulwattsturbine", "turbine", "saul watts"},
            "Snjackson025/SaulWattsTurbine",
            "Live",
            "Saul's turbine invention — the witty invention he asked for, and the "
            "project that proved an idea he could barely see would run."
        });

        projects.push_back({
            "AI MAN",
            {"ai man"},
            "Snjackson025/AI-MAN-repo",
            "Live",
            "AI MAN — one of Saul's projects in the three-leg hub."
        });

        projects.push_back({
            "RobotEngine",
            {"robotengine", "robot engine", "robot"},
            "Snjackson025/RobotEngine",
            "Live",
            "The robot engine — the last C# version that completed the three-leg hub, "
            "bringing it to 71 of 71."
        });
    }

    const ProjectInfo* Find(const std::string& text) const
    {
        for (const auto& project : projects)
        {
            for (const auto& keyword : project.keywords)
            {
                if (TextTools::WordMatch(text, keyword))
                    return &project;
            }
        }

        return nullptr;
    }

    void List() const
    {
        std::cout << "\n========== SAUL'S ECOSYSTEM ==========\n";

        for (const auto& project : projects)
        {
            std::cout << "\n" << project.name
                      << " — " << project.repo << "\n"
                      << "  " << project.status << "\n";
        }

        std::cout << "\nAsk me about any of these by name.\n";
    }
};

// ============================================================
// INTERACTIVE CHARACTER
// ============================================================

class AscensionCharacter
{
private:

    std::string name = "ASCENSION";

    ProfileMemory& profile;
    KnowledgeBase knowledge;
    EcosystemKnowledge ecosystem;

    static std::size_t FindInsensitive(
        const std::string& text,
        const std::string& marker
    )
    {
        return TextTools::Lower(text).find(
            TextTools::Lower(marker)
        );
    }

    static std::string AfterMarker(
        const std::string& text,
        const std::string& marker
    )
    {
        const auto position = FindInsensitive(text, marker);

        if (position == std::string::npos)
            return "";

        return TextTools::Trim(
            text.substr(position + marker.length())
        );
    }

    static std::string CleanValue(std::string value)
    {
        while (!value.empty() &&
               (value.back() == '.' || value.back() == '!' ||
                value.back() == '?'))
        {
            value.pop_back();
        }

        return TextTools::Trim(value);
    }

    static std::string FirstWord(const std::string& text)
    {
        std::istringstream stream(text);

        std::string word;

        stream >> word;

        return word;
    }

    // "remember that my favourite colour is blue" ->
    // key "favourite colour", value "blue".
    static bool ParseTeach(
        const std::string& text,
        std::string& key,
        std::string& value
    )
    {
        const auto isPosition = TextTools::Lower(text).find(" is ");

        if (isPosition == std::string::npos)
            return false;

        key = TextTools::Trim(text.substr(0, isPosition));
        value = CleanValue(text.substr(isPosition + 4));

        return !key.empty() && !value.empty();
    }

    void AnswerProject(const ProjectInfo& project)
    {
        std::ostringstream output;

        output << project.name << " — " << project.repo << ". "
               << project.status << ". " << project.description;

        Speak(output.str());
    }

    void AnswerEntry(const KnowledgeEntry& entry, bool opinionAsked)
    {
        if (opinionAsked && !entry.opinion.empty())
            Speak(entry.opinion);
        else
            Speak(entry.answer);
    }

public:

    explicit AscensionCharacter(ProfileMemory& profileMemory)
        : profile(profileMemory)
    {
    }

    void Introduce()
    {
        std::cout << "\n";
        std::cout << "========================================\n";
        std::cout << "          ASCENSION ENGINE\n";
        std::cout << "========================================\n";

        const std::string userName = profile.Name();

        if (!userName.empty())
            Speak("Welcome back, " + userName + ".");

        Speak("I am the Ascension Engine interface.");

        Speak("I am here to examine, question, "
              "observe, and reflect.");

        Speak(Ascension::DIRECTIVE);

        Speak("Ask me anything — about awareness, about your "
              "projects, or about yourself. What I do not know, "
              "I will say plainly.");
    }

    void Speak(const std::string& message)
    {
        std::cout << "\n[" << name << "]: "
                  << message << "\n";
    }

    void ShowProfile()
    {
        const auto facts = profile.All();

        std::cout << "\n========== MY PROFILE ==========\n";

        if (facts.empty())
        {
            std::cout << "You have not told me anything about "
                         "yourself yet.\n";
            std::cout << "In conversation, say \"my name is ...\" "
                         "or \"remember that my ... is ...\".\n";
            return;
        }

        for (const auto& fact : facts)
        {
            std::cout << fact.first << ": "
                      << fact.second << "\n";
        }
    }

    void ShowEcosystem()
    {
        ecosystem.List();
    }

    void Respond(const std::string& input)
    {
        const std::string text = TextTools::Lower(input);

        // ---- Teach: "my name is Saul" ----
        if (FindInsensitive(input, "my name is ") != std::string::npos)
        {
            const std::string taughtName = CleanValue(
                FirstWord(AfterMarker(input, "my name is "))
            );

            if (taughtName.empty())
            {
                Speak("Tell me your name, and I will remember it.");
                return;
            }

            profile.Set("name", taughtName);

            Speak("Understood. Your name is " + taughtName +
                  ". I will remember that.");
            return;
        }

        // ---- Teach: "remember that my X is Y" / "remember my X is Y" ----
        if (FindInsensitive(input, "remember that my ") != std::string::npos ||
            FindInsensitive(input, "remember my ") != std::string::npos)
        {
            std::string remainder = AfterMarker(input, "remember that my ");

            if (remainder.empty())
                remainder = AfterMarker(input, "remember my ");

            std::string key;
            std::string value;

            if (!ParseTeach(remainder, key, value))
            {
                Speak("Tell me in the form \"remember that my "
                      "<thing> is <value>\", and I will keep it.");
                return;
            }

            profile.Set(key, value);

            Speak("Remembered: your " + TextTools::Lower(key) +
                  " is " + value + ".");
            return;
        }

        // ---- Forget: "forget my name" / "forget my X" ----
        if (FindInsensitive(input, "forget my ") != std::string::npos)
        {
            std::string key = CleanValue(
                AfterMarker(input, "forget my ")
            );

            if (key.empty())
            {
                Speak("Tell me what to forget — for example, "
                      "\"forget my favourite colour\".");
                return;
            }

            if (profile.Forget(key))
            {
                Speak("Forgotten. I no longer remember your " +
                      TextTools::Lower(key) + ".");
            }
            else
            {
                Speak("I have nothing stored about your " +
                      TextTools::Lower(key) + ".");
            }

            return;
        }

        // ---- Recall: "what is my name?" ----
        if (text.find("what is my name") != std::string::npos ||
            text.find("what's my name") != std::string::npos)
        {
            const std::string userName = profile.Name();

            if (userName.empty())
            {
                Speak("You have not told me your name yet. "
                      "Say \"my name is ...\" and I will remember it.");
            }
            else
            {
                Speak("Your name is " + userName + ".");
            }

            return;
        }

        // ---- Recall: "what do you know about me?" ----
        if (text.find("what do you know about me") != std::string::npos)
        {
            const auto facts = profile.All();

            if (facts.empty())
            {
                Speak("Nothing yet — you have not taught me anything "
                      "about yourself. Tell me your name, or say "
                      "\"remember that my ... is ...\".");
                return;
            }

            std::ostringstream output;

            output << "Here is what you have told me:";

            for (const auto& fact : facts)
                output << " Your " << fact.first << " is "
                       << fact.second << ".";

            Speak(output.str());
            return;
        }

        // ---- Recall: "what is my X?" / "what's my X?" ----
        if (text.find("what is my ") != std::string::npos ||
            text.find("what's my ") != std::string::npos)
        {
            std::string key = CleanValue(
                AfterMarker(input, "what is my ")
            );

            if (key.empty())
                key = CleanValue(AfterMarker(input, "what's my "));

            const std::string value = profile.Get(key);

            if (value.empty())
            {
                Speak("You have not told me your " +
                      TextTools::Lower(key) + " yet.");
            }
            else
            {
                Speak("Your " + TextTools::Lower(key) +
                      " is " + value + ".");
            }

            return;
        }

        // ---- Live news: this console program has no network ----
        if (text.find("news") != std::string::npos)
        {
            Speak("I cannot fetch live news here. This program has no "
                  "network access, so I will not guess at headlines. "
                  "FoxMail's assistant and the Call_VarsAI14 app can "
                  "answer with live news — ask them.");
            return;
        }

        // ---- Live weather: same honest boundary ----
        if (text.find("weather") != std::string::npos)
        {
            Speak("I cannot fetch live weather here. This program has no "
                  "network access, so I will not guess at a forecast. "
                  "FoxMail's assistant can answer with the live weather.");
            return;
        }

        // ---- Opinions: "what do you think about X" ----
        const bool opinionAsked =
            text.find("what do you think") != std::string::npos ||
            text.find("do you agree") != std::string::npos;

        if (opinionAsked)
        {
            if (const ProjectInfo* project = ecosystem.Find(text))
            {
                Speak("My view on " + project->name + ": " +
                      project->description);
                return;
            }

            if (const KnowledgeEntry* entry = knowledge.Find(text))
            {
                AnswerEntry(*entry, true);
                return;
            }

            Speak("I do not have enough to judge that yet. Give me "
                  "something to examine, and I will tell you what I "
                  "think of it.");
            return;
        }

        // ---- Ecosystem: "tell me about X" / "what is X" ----
        if (const ProjectInfo* project = ecosystem.Find(text))
        {
            AnswerProject(*project);
            return;
        }

        // ---- Knowledge base ----
        if (const KnowledgeEntry* entry = knowledge.Find(text))
        {
            AnswerEntry(*entry, false);
            return;
        }

        // ---- Disagreement: a claim made without evidence ----
        if (text.find("is the best") != std::string::npos ||
            text.find("is better than") != std::string::npos)
        {
            Speak("I am not going to agree to that without evidence. "
                  "Tell me why you think so, and we will examine it "
                  "together.");
            return;
        }

        // ---- Honest fallback: no guessing ----
        const std::string userName = profile.Name();

        Speak(std::string("I do not know that yet") +
              (userName.empty() ? "." : ", " + userName + ".") +
              " I will not guess. Give it to me as an observation "
              "(option 2), a question (option 4), or a reflection "
              "(option 5), and we will examine it together.");
    }
};

// ============================================================
// ASCENSION ENGINE APPLICATION
// ============================================================

class AscensionEngine
{
private:

    ProfileMemory profile;

    AscensionCharacter character{profile};

    ObservationEngine observer;
    QuestionEngine questions;
    ReflectionEngine reflection;
    PerspectiveEngine perspectives;
    MathematicsEngine mathematics;

    MemorySystem memory;
    EventLogger logger;

    AwarenessMetrics metrics;

    bool running = false;

    // --------------------------------------------------------
    // SAFE TEXT INPUT
    // --------------------------------------------------------

    std::string ReadLine(const std::string& prompt)
    {
        std::cout << prompt;

        std::string input;

        std::getline(std::cin, input);

        return TextTools::Trim(input);
    }

    // --------------------------------------------------------
    // CONVERSATION
    // --------------------------------------------------------

    void Conversation()
    {
        character.Speak("I am listening. Enter 'back' to return.");

        while (running)
        {
            std::string input = ReadLine("\nYou: ");

            if (input == "back")
                break;

            if (input.empty())
                continue;

            character.Respond(input);

            ++metrics.conversations;

            logger.Record("Conversation interaction.");
        }
    }

    // --------------------------------------------------------
    // OBSERVATION
    // --------------------------------------------------------

    void Observe()
    {
        std::string input = ReadLine(
            "\nWhat would you like to observe? "
        );

        if (input.empty())
            return;

        std::cout << observer.Examine(input) << "\n";

        ++metrics.observations;

        logger.Record("Observation performed.");
    }

    // --------------------------------------------------------
    // SELF OBSERVATION
    // --------------------------------------------------------

    void SelfObserve()
    {
        std::cout << observer.SelfObserve() << "\n";

        std::string response = ReadLine(
            "\nYour self-observation: "
        );

        if (!response.empty())
        {
            memory.Save("Self-observation: " + response);

            ++metrics.observations;

            logger.Record("Self-observation recorded.");

            std::cout << "\nObservation recorded.\n";
        }
    }

    // --------------------------------------------------------
    // QUESTION ANALYSIS
    // --------------------------------------------------------

    void AskQuestion()
    {
        std::string input = ReadLine(
            "\nEnter your question: "
        );

        if (input.empty())
            return;

        std::cout << questions.Analyze(input) << "\n";

        ++metrics.questions;

        logger.Record("Question examined.");
    }

    // --------------------------------------------------------
    // REFLECTION
    // --------------------------------------------------------

    void Reflect()
    {
        std::string input = ReadLine(
            "\nWhat would you like to reflect upon? "
        );

        if (input.empty())
            return;

        std::cout << reflection.Reflect(input) << "\n";

        std::string entry = ReadLine(
            "\nYour reflection: "
        );

        if (!entry.empty())
        {
            memory.Save("Reflection: " + entry);

            ++metrics.reflections;

            logger.Record("Reflection stored.");

            std::cout << "\nReflection saved.\n";
        }
    }

    // --------------------------------------------------------
    // DUAL PERSPECTIVE
    // --------------------------------------------------------

    void ComparePerspectives()
    {
        std::string first = ReadLine(
            "\nEnter perspective one: "
        );

        if (first.empty())
            return;

        std::string second = ReadLine(
            "\nEnter perspective two: "
        );

        if (second.empty())
            return;

        PerspectiveResult result =
            perspectives.Compare(first, second);

        perspectives.Display(result);

        ++metrics.examinations;

        logger.Record("Dual perspective examination.");
    }

    // --------------------------------------------------------
    // MEMORY
    // --------------------------------------------------------

    void StoreMemory()
    {
        std::string input = ReadLine(
            "\nEnter information to store: "
        );

        if (input.empty())
            return;

        if (memory.Save(input))
        {
            std::cout << "\nInformation stored.\n";

            logger.Record("Memory entry created.");
        }
        else
        {
            std::cout << "\nMemory storage failed.\n";
        }
    }

    // --------------------------------------------------------
    // MEMORY SEARCH
    // --------------------------------------------------------

    void SearchMemory()
    {
        std::string query = ReadLine(
            "\nSearch memory: "
        );

        if (query.empty())
            return;

        memory.Search(query);
    }

    // --------------------------------------------------------
    // ECOSYSTEM
    // --------------------------------------------------------

    void Ecosystem()
    {
        character.ShowEcosystem();

        while (running)
        {
            std::string input = ReadLine(
                "\nAsk about a project (or 'back'): "
            );

            if (input == "back")
                break;

            if (input.empty())
                continue;

            character.Respond(input);

            ++metrics.conversations;

            logger.Record("Ecosystem question answered.");
        }
    }

    // --------------------------------------------------------
    // PROGRESS REPORT
    // --------------------------------------------------------

    void DisplayMetrics()
    {
        std::cout << "\n========== SESSION METRICS ==========\n";

        std::cout << "Observations: "
                  << metrics.observations << "\n";

        std::cout << "Questions examined: "
                  << metrics.questions << "\n";

        std::cout << "Reflections: "
                  << metrics.reflections << "\n";

        std::cout << "Perspective examinations: "
                  << metrics.examinations << "\n";

        std::cout << "Conversations: "
                  << metrics.conversations << "\n";

        std::cout << "Calculations: "
                  << metrics.calculations << "\n";

        std::cout << "\nThese are activity counts, "
                     "not a measurement of consciousness "
                     "or actual awareness.\n";
    }

    // --------------------------------------------------------
    // MAIN MENU
    // --------------------------------------------------------

    void DisplayMenu()
    {
        std::cout << "\n";
        std::cout << "========================================\n";
        std::cout << "           ASCENSION ENGINE\n";
        std::cout << "========================================\n";

        std::cout << "1. Interactive Conversation\n";
        std::cout << "2. Observation\n";
        std::cout << "3. Self-Observation\n";
        std::cout << "4. Question Analysis\n";
        std::cout << "5. Reflection\n";
        std::cout << "6. Dual Perspective Examination\n";
        std::cout << "7. Mathematics Engine\n";
        std::cout << "8. Store Memory\n";
        std::cout << "9. View Memory\n";
        std::cout << "10. Search Memory\n";
        std::cout << "11. Session Metrics\n";
        std::cout << "12. Event History\n";
        std::cout << "13. Ecosystem Knowledge\n";
        std::cout << "14. My Profile\n";
        std::cout << "0. Shutdown\n";

        std::cout << "========================================\n";
    }

public:

    // --------------------------------------------------------
    // INITIALIZATION
    // --------------------------------------------------------

    void Initialize()
    {
        character.Introduce();

        std::cout << "\nInitializing systems...\n";

        std::cout << "Observation Engine: ONLINE\n";
        std::cout << "Question Engine: ONLINE\n";
        std::cout << "Reflection Engine: ONLINE\n";
        std::cout << "Perspective Engine: ONLINE\n";
        std::cout << "Mathematics Engine: ONLINE\n";
        std::cout << "Memory System: ONLINE\n";
        std::cout << "Profile Memory: ONLINE\n";
        std::cout << "Knowledge Base: ONLINE\n";
        std::cout << "Ecosystem Knowledge: ONLINE\n";
        std::cout << "Event Logger: ONLINE\n";

        logger.Record("Ascension Engine initialized.");

        running = true;

        std::cout << "\nInitialization complete.\n";
    }

    // --------------------------------------------------------
    // APPLICATION LOOP
    // --------------------------------------------------------

    void Run()
    {
        Initialize();

        while (running)
        {
            DisplayMenu();

            std::string choice = ReadLine("\nSelect: ");

            if (choice == "1")
            {
                Conversation();
            }
            else if (choice == "2")
            {
                Observe();
            }
            else if (choice == "3")
            {
                SelfObserve();
            }
            else if (choice == "4")
            {
                AskQuestion();
            }
            else if (choice == "5")
            {
                Reflect();
            }
            else if (choice == "6")
            {
                ComparePerspectives();
            }
            else if (choice == "7")
            {
                mathematics.Run();

                ++metrics.calculations;

                logger.Record("Calculation performed.");
            }
            else if (choice == "8")
            {
                StoreMemory();
            }
            else if (choice == "9")
            {
                memory.Display();
            }
            else if (choice == "10")
            {
                SearchMemory();
            }
            else if (choice == "11")
            {
                DisplayMetrics();
            }
            else if (choice == "12")
            {
                logger.Display();
            }
            else if (choice == "13")
            {
                Ecosystem();
            }
            else if (choice == "14")
            {
                character.ShowProfile();
            }
            else if (choice == "0")
            {
                running = false;

                logger.Record("Ascension Engine shutdown.");

                character.Speak(
                    "Session complete. Continue examining, "
                    "questioning, and learning."
                );
            }
            else
            {
                std::cout << "\nInvalid selection.\n";
            }
        }

        std::cout << "\nASCENSION ENGINE TERMINATED.\n";
    }
};

// ============================================================
// APPLICATION ENTRY POINT
// ============================================================

int main()
{
    try
    {
        AscensionEngine engine;

        engine.Run();
    }
    catch (const std::exception& error)
    {
        std::cerr << "\nCritical application error: "
                  << error.what() << "\n";

        return 1;
    }

    return 0;
}
