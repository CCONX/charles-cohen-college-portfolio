CS 300 Project One —  Pseudocode and Runtime Analysis
Charles Cohen
SNHU
1. Vector Data Structure
1a. Open, read, parse, and validate (vector)
openFile(filePath)
    if file cannot be opened
        print error message
        return false
    return true

parseLine(line, courses)
    tokens ← split line by ','
    if tokens.length < 2
        print error: "line has fewer than 2 tokens"
        return false
    courseNumber ← tokens[0]
    name ← tokens[1]
    prerequisites ← tokens[2 ... end]
    create a Course with courseNumber, name, prerequisites
    courses.push_back(course)          // append to the vector
    return true

loadCourses(filePath)
    if not openFile(filePath)
        return empty vector
    courses ← empty vector of Course
    for each line in file
        parseLine(line, courses)       // returns false on a format error
        if parseLine returned false
            print error and stop loading
            return empty vector
    // second pass: validate every prerequisite exists in the file
    for each course in courses
        for each prereq in course.prerequisites
            if no course in courses has courseNumber == prereq
                print error: "prerequisite " + prereq + " does not exist"
                return empty vector
    return courses
1b. Print all courses in alphanumeric order (vector)
printAllCourses(courses)
    // sort the vector by courseNumber (lowest to highest)
    sort courses by courseNumber
    for each course in courses
        print course.courseNumber + ": " + course.name
        for each prereq in course.prerequisites
            print "  " + prereq
1c. Search and print a single course (vector)
searchCourse(courses, courseNumber)
    for each course in courses
        if course.courseNumber == courseNumber
            print course.courseNumber + ": " + course.name
            for each prereq in course.prerequisites
                print "  " + prereq
            return
    print "course not found"
2. Hash Table Data Structure
2a. Open, read, parse, and validate (hash table)
openFile(filePath)
    if file cannot be opened
        print error message
        return false
    return true

parseLine(line, hashTable)
    tokens ← split line by ','
    if tokens.length < 2
        print error: "line has fewer than 2 tokens"
        return false
    courseNumber ← tokens[0]
    name ← tokens[1]
    prerequisites ← tokens[2 ... end]
    create a Course with courseNumber, name, prerequisites
    hashTable.put(courseNumber, course)     // key is courseNumber
    return true

loadCourses(filePath)
    if not openFile(filePath)
        return empty hash table
    hashTable ← new HashTable<String, Course>
    for each line in file
        parseLine(line, hashTable)
        if parseLine returned false
            print error and stop loading
            return empty hash table
    // second pass: validate prerequisites (O(1) per check)
    for each course in hashTable.values()
        for each prereq in course.prerequisites
            if not hashTable.containsKey(prereq)
                print error: "prerequisite " + prereq + " does not exist"
                return empty hash table
    return hashTable
2b. Print all courses in alphanumeric order (hash table)
printAllCourses(hashTable)
    keys ← hashTable.keys()
    sort keys alphabetically
    for each key in keys
        course ← hashTable.get(key)
        print course.courseNumber + ": " + course.name
        for each prereq in course.prerequisites
            print "  " + prereq
2c. Search and print a single course (hash table)
searchCourse(hashTable, courseNumber)
    if not hashTable.containsKey(courseNumber)
        print "course not found"
        return
    course ← hashTable.get(courseNumber)
    print course.courseNumber + ": " + course.name
    for each prereq in course.prerequisites
        print "  " + prereq
3. Binary Search Tree Data Structure
3a. Open, read, parse, and validate (tree)
openFile(filePath)
    if file cannot be opened
        print error message
        return false
    return true

parseLine(line, tree)
    tokens ← split line by ','
    if tokens.length < 2
        print error: "line has fewer than 2 tokens"
        return false
    courseNumber ← tokens[0]
    name ← tokens[1]
    prerequisites ← tokens[2 ... end]
    create a Course with courseNumber, name, prerequisites
    tree.insert(courseNumber, course)     // BST key is courseNumber
    return true

loadCourses(filePath)
    if not openFile(filePath)
        return empty tree
    tree ← new BinarySearchTree<String, Course>
    for each line in file
        parseLine(line, tree)
        if parseLine returned false
            print error and stop loading
            return empty tree
    // second pass: validate prerequisites (O(log n) per check)
    for each course in tree.inOrderTraversal()
        for each prereq in course.prerequisites
            if not tree.contains(prereq)
                print error: "prerequisite " + prereq + " does not exist"
                return empty tree
    return tree
3b. Print all courses in alphanumeric order (tree)
printAllCourses(tree)
    // in-order traversal visits nodes in ascending courseNumber order
    for each course in tree.inOrderTraversal()
        print course.courseNumber + ": " + course.name
        for each prereq in course.prerequisites
            print "  " + prereq
3c. Search and print a single course (tree)
searchCourse(tree, courseNumber)
    if not tree.contains(courseNumber)
        print "course not found"
        return
    course ← tree.get(courseNumber)
    print course.courseNumber + ": " + course.name
    for each prereq in course.prerequisites
        print "  " + prereq
4. Menu Pseudocode
main
    courses ← null   // data structure is empty until Option 1 is run

    loop
        print "1. Load Data Structure"
        print "2. Print Course List"
        print "3. Print Course"
        print "9. Exit"
        read choice

        if choice == 1
            courses ← loadCourses("courses.csv")
            if courses is empty
                print "no courses loaded"
            else
                print courses.size() + " courses loaded"

        else if choice == 2
            if courses is empty
                print "load data first (Option 1)"
            else
                printAllCourses(courses)

        else if choice == 3
            if courses is empty
                print "load data first (Option 1)"
            else
                read courseNumber
                searchCourse(courses, courseNumber)

        else if choice == 9
            print "Good bye."
            break

        else
            print "invalid choice"
Runtime Analysis (Big O)
The analysis below covers only the file-loading and course-object creation pseudocode for each data structure. The menu and search/print functions are excluded as specified. Assume there are n courses stored.
Reading the file and creating course objects is O(n) for all three structures. The difference comes from insertion and prerequisite validation: the vector does an O(n) scan per prerequisite (O(n²) overall), the hash table does O(1) per prerequisite (O(n) overall), and the BST does O(log n) per prerequisite (O(n log n) overall).
Advantages and Disadvantages
Vector
Advantages: simple to implement, contiguous memory gives good cache locality, and sorting is easy with a standard sort function. Disadvantages: inserting is O(1) amortized only at the end — inserting in the middle is O(n). Search is O(n) linear. Memory is allocated in one block, which can waste space if the vector is over-allocated, or require reallocation if under-allocated.
Hash Table
Advantages: O(1) average-case lookup, insert, and delete. Fastest structure for the search/print single course requirement (Option 3). Disadvantages: no inherent ordering, so printing all courses sorted requires collecting and sorting keys (O(n log n) extra). Hash collisions can degrade to O(n) in the worst case if the hash function is poor. Memory overhead for the table and buckets.
Binary Search Tree
Advantages: O(log n) average search/insert, and in-order traversal naturally produces sorted output — ideal for Option 2 without extra sorting. Disadvantages: unbalanced input (e.g., sorted data) degrades to O(n) operations. Memory overhead for left/right pointers per node. More complex to implement than a vector.
Recommendation
I recommend the hash table for this application. ABCU advisors need fast lookup of a single course by its number (Option 3), which the hash table provides in O(1) average time. The loading and validation step is also O(n) total instead of O(n²) for the vector or O(n log n) for the BST. The one downside is that printing the sorted course list (Option 2) requires sorting keys first, but that is a one-time O(n log n) operation done only when requested — an acceptable trade-off given that single-course lookups will be the most frequent operation. If sorted output were the primary need and lookups were rare, the BST would be the better choice thanks to its natural in-order traversal.

## Runtime Analysis Table

| Data Structure | Operation | Cost / Line | Times Executed |
|---|---|---|---|
| Data Structure | Operation | Cost / Line | Times Executed |
| Vector | openFile | 1 | 1 |
| Vector | parseLine (per line) | 1 | n |
| Vector | push_back (per line) | 1 | n |
| Vector | prereq validation (per prereq) | n (linear scan) | n |
| Vector | Total loading | O(n²) | — |
| Hash Table | openFile | 1 | 1 |
| Hash Table | parseLine (per line) | 1 | n |
| Hash Table | put (per line) | 1 (avg) | n |
| Hash Table | prereq validation (per prereq) | 1 (avg) | n |
| Hash Table | Total loading | O(n) | — |
| Tree (BST) | openFile | 1 | 1 |
| Tree (BST) | parseLine (per line) | 1 | n |
| Tree (BST) | insert (per line) | log n (avg) | n |
| Tree (BST) | prereq validation (per prereq) | log n (avg) | n |
| Tree (BST) | Total loading | O(n log n) | — |