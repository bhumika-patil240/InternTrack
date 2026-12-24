// INTERNTRACK - Internship Eligibility Finder

// Internship database
const internships = [
    {
        title: "Python Developer",
        company: "Tech Solutions",
        branch: "CSE",
        minSemester: 3,
        maxSemester: 8,
        minCGPA: 7.0,
        skill: "Python"
    },
    {
        title: "Java Developer",
        company: "CodeWorks",
        branch: "CSE",
        minSemester: 3,
        maxSemester: 8,
        minCGPA: 7.5,
        skill: "Java"
    },
    {
        title: "Data Analyst",
        company: "DataHub",
        branch: "ANY",
        minSemester: 3,
        maxSemester: 8,
        minCGPA: 6.5,
        skill: "SQL"
    },
    {
        title: "Web Developer",
        company: "WebTech",
        branch: "ANY",
        minSemester: 2,
        maxSemester: 8,
        minCGPA: 6.0,
        skill: "HTML"
    },
    {
        title: "Communication Intern",
        company: "Bright Future",
        branch: "ANY",
        minSemester: 1,
        maxSemester: 8,
        minCGPA: 5.5,
        skill: "Communication"
    }
];

// Store student details
let students = [];

// Linear search function for student USN
function searchStudent(usn) {
    for (let i = 0; i < students.length; i++) {
        if (students[i].usn.toLowerCase() === usn.toLowerCase()) {
            return i;
        }
    }
    return -1;
}

// Check whether student has required skill
function hasSkill(student, requiredSkill) {
    return student.skills.some(
        skill => skill.trim().toLowerCase() === requiredSkill.toLowerCase()
    );
}

// Check internship eligibility
function checkEligibility(student, internship) {

    let reasons = [];

    if (
        internship.branch !== "ANY" &&
        internship.branch !== student.branch
    ) {
        reasons.push("Branch requirement not satisfied");
    }

    if (
        student.semester < internship.minSemester ||
        student.semester > internship.maxSemester
    ) {
        reasons.push("Semester requirement not satisfied");
    }

    if (student.cgpa < internship.minCGPA) {
        reasons.push(
            "Minimum required CGPA is " + internship.minCGPA
        );
    }

    if (!hasSkill(student, internship.skill)) {
        reasons.push(
            "Required skill missing: " + internship.skill
        );
    }

    return reasons;
}

// Display eligibility results
function displayResults(student) {

    const resultContent = document.getElementById("resultContent");

    let eligibleCount = 0;

    let output = `
        <h3>Eligibility Report for ${student.name}</h3>
        <p><b>USN:</b> ${student.usn}</p>
        <p><b>CGPA:</b> ${student.cgpa}</p>
        <hr>
    `;

    internships.forEach(internship => {

        let reasons = checkEligibility(student, internship);

        if (reasons.length === 0) {

            eligibleCount++;

            output += `
                <div class="job-card">
                    <h3>${internship.title}</h3>
                    <p>Company: ${internship.company}</p>
                    <p style="color:green;font-weight:bold;">
                        ELIGIBLE
                    </p>
                </div>
            `;

        } else {

            output += `
                <div class="job-card">
                    <h3>${internship.title}</h3>
                    <p>Company: ${internship.company}</p>
                    <p style="color:red;font-weight:bold;">
                        NOT ELIGIBLE
                    </p>
                    <p>Reasons:</p>
                    <ul>
                        ${reasons.map(reason => `<li>${reason}</li>`).join("")}
                    </ul>
                </div>
            `;
        }
    });

    output += `
        <hr>
        <h3>Summary</h3>
        <p>Total internships: ${internships.length}</p>
        <p style="color:green;">Eligible: ${eligibleCount}</p>
        <p style="color:red;">
            Not eligible: ${internships.length - eligibleCount}
        </p>
    `;

    resultContent.innerHTML = output;
}

// Student registration form
document.getElementById("studentForm").addEventListener("submit", function(event) {

    event.preventDefault();

    const student = {
        name: document.getElementById("name").value.trim(),
        usn: document.getElementById("usn").value.trim(),
        branch: document.getElementById("branch").value,
        semester: Number(document.getElementById("semester").value),
        cgpa: Number(document.getElementById("cgpa").value),
        skills: document.getElementById("skills").value
            .split(",")
            .map(skill => skill.trim())
            .filter(skill => skill !== "")
    };

    if (
        !student.name ||
        !student.usn ||
        !student.branch ||
        !Number.isInteger(student.semester) ||
        student.semester < 1 ||
        student.semester > 8 ||
        !Number.isFinite(student.cgpa) ||
        student.cgpa < 0 ||
        student.cgpa > 10 ||
        student.skills.length === 0
    ) {
        alert("Please enter valid student details.");
        return;
    }

    // Linear search prevents duplicate USN registration
    if (searchStudent(student.usn) !== -1) {
        alert("This USN is already registered!");
        return;
    }

    students.push(student);

    alert("Student registered successfully!");

    displayResults(student);

    document.getElementById("results").scrollIntoView({
        behavior: "smooth"
    });

    this.reset();
});

// Linear search for internship by title
function searchInternship() {

    const keyword = document.getElementById("searchJob").value
        .trim().toLowerCase();

    const matches = [];

    for (let i = 0; i < internships.length; i++) {

        if (internships[i].title.toLowerCase().includes(keyword)) {
            matches.push(internships[i]);
        }
    }

    showInternships(matches);
}

// Display internship list
function showInternships(list) {

    const container = document.getElementById("jobList");

    if (list.length === 0) {
        container.innerHTML = "<p>No internships found.</p>";
        return;
    }

    container.innerHTML = list.map(job => `
        <div class="job-card">
            <h3>${job.title}</h3>
            <p>Company: ${job.company}</p>
            <p>Minimum CGPA: ${job.minCGPA}</p>
            <p>Required Skill: ${job.skill}</p>
        </div>
    `).join("");
}

// Bubble sort by minimum CGPA
function sortInternships() {

    let sorted = [...internships];

    for (let i = 0; i < sorted.length - 1; i++) {

        for (let j = 0; j < sorted.length - i - 1; j++) {

            if (sorted[j].minCGPA > sorted[j + 1].minCGPA) {

                let temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    showInternships(sorted);
}

// Initial internship display
showInternships(internships);