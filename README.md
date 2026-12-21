# Charles Cohne College Portfolio

# CS 250 - Software Development Lifecycle

## Sprint Review and Retrospective Submission

**Repository:** https://github.com/CCONX/charles-cohne-college-portfolio  
**Collaborator Invite Link:** https://github.com/CCONX/charles-cohne-college-portfolio/invitations (pending dantzlerd)

This portfolio artifact contains the Sprint Review and Retrospective deliverable from the SNHU Travel project, demonstrating application of Scrum-Agile practices including:
- User story development and refinement
- Sprint planning and goal management
- Role-based responsibilities (Scrum Master, Product Owner, Development Team)
- Handling scope changes through backlog reprioritization
- Communication practices across Scrum events

---

## Portfolio Reflection

## Essential Questions

### How do I interpret user needs and implement them into a program? How does creating "user stories" help with this?

User stories transform abstract requirements into concrete scenarios that are testable and tied to customer value. For SNHU Travel, stories like "As a traveler, I want to search for destinations so that I can compare travel options" clarified scope, acceptance criteria, and made the work estimable within sprints. This approach keeps the focus on user outcomes rather than technical tasks.

### How do I approach developing programs? What Agile processes do I hope to incorporate into my future development work?

I approach development through iterative cycles with frequent inspection and adaptation points. I plan to incorporate sprint planning for value-based prioritization, daily standups for transparency and blocker removal, sprint reviews for stakeholder feedback, and retrospectives for continuous improvement. The Definition of Done ensures quality standards, and empowered teams can make implementation decisions without waiting for external approval.

### What does it mean to be a good team member in software development?

A good team member communicates proactively with clear, respectful updates; shares ownership of team goals and sprint commitments; contributes to all ceremonies with focus and preparation; adapts gracefully to changing priorities; supports teammates through testing and documentation; and focuses on collective success over individual task completion. In Scrum, this means facilitating check-ins, clarifying blockers, and maintaining commitment to delivering working software.

---

# CS 255 - System Analysis and Design

### Reflection – DriverPass Projects
### Summary of the DriverPass Project  
DriverPass was a client seeking a system that would help students prepare for their driving tests by offering online practice exams and scheduling on‑the‑road training. My role was to gather requirements from the client interview and design a system that could manage users, reservations, instructors, vehicles, and training packages.

### What I Did Well  
I translated the interview transcript into clear, structured requirements and produced diagrams that accurately reflected the client’s needs. My system design stayed consistent with the business requirements, and I made sure each component had a clear purpose and relationship within the system.

### What I Would Revise  
If I were to revise one part, I would refine some of the functional requirements to be more measurable and specific. Adding clearer acceptance criteria would make the system easier to validate during testing and reduce ambiguity for developers.

### Interpreting and Implementing User Needs  
I focused on what the client emphasized—flexibility in scheduling, accurate tracking of user activity, and a simple interface for both students and staff. I translated those needs into system components, workflows, and constraints. Considering user needs is essential because a system that doesn’t match real workflows or expectations becomes frustrating, inefficient, or unusable.

### My Approach to Designing Software  
I start by understanding the problem domain, then break it down into smaller functional pieces. I rely on diagrams, use cases, and iterative refinement to make sure the design stays aligned with user goals. In the future, I plan to use more structured techniques like user stories, activity flows, and early prototyping to validate designs before development begins.

---

# CS 300 - Analysis and Design

## Portfolio Reflection 

### Essential Questions

### What was the problem you were solving in the projects for this course?
The problem was helping ABCU academic advisors quickly access and organize computer science course information. Advisors needed to (1) print all courses in alphanumeric order by course number, and (2) look up an individual course and see its title and prerequisites. The data lived in a CSV file, so the challenge was importing it, storing it efficiently, and making both operations fast and reliable.

### How did you approach the problem? Consider why data structures are important to understand.
I approached it by first designing pseudocode for three different data structures — vector, hash table, and binary search tree — then implementing the vector version in working C++ code. Data structures matter because they directly determine how fast your program runs and how much memory it uses. A vector gives you simple, contiguous storage but O(n) search; a hash table gives O(1) average lookup but no natural ordering; a BST gives O(log n) lookup and naturally sorted output. Understanding these trade-offs lets you pick the right tool for the job rather than forcing one structure to do everything.

### How did you overcome any roadblocks you encountered while going through the activities or project?
One roadblock was handling CSV parsing robustly — courses with no prerequisites still had trailing commas, and empty fields had to be skipped so they weren't stored as bogus prerequisites. I solved this by writing a `trim()` helper and skipping empty fields during parsing. Another was making course lookups case-insensitive so advisors could type "cscI300" or "CSCI300" and get the same result. I handled that with an `equalsIgnoreCase()` comparison. The pseudocode milestones also helped me catch design issues — like validating that every prerequisite actually exists in the file — before I wrote real code.

### How has your work on this project expanded your approach to designing software and developing programs?
It taught me to design before coding. Writing pseudocode for three data structures forced me to think through edge cases — empty files, missing prerequisites, duplicate course numbers — before I ever compiled. It also showed me the value of Big O analysis: instead of guessing which structure would be fastest, I could compare them mathematically. Now I start every project by asking what operations will be most frequent and choosing a data structure that optimizes for those operations.

### How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?
I now write more modular code with single-responsibility functions — one function to parse CSV, one to load, one to sort, one to print, one to search. I use descriptive variable names (`courseList`, `dataLoaded`, `courseNumber`) and comments that explain why something is done, not just what. I also separate data loading from the menu loop so the program can reload data without restarting, and I validate input at every step (file open, malformed lines, invalid menu choices) so failures are graceful rather than cryptic crashes.
