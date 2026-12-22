// ============================================================
// SMART HOSPITAL MANAGEMENT SYSTEM
// C++ BACKEND CONNECTED VERSION
// ============================================================

let patients = [];
let treatmentHistory = [];


// ============================================================
// SECTION NAVIGATION
// ============================================================

function showSection(sectionId) {

    let sections =
        document.querySelectorAll(".section");

    sections.forEach(function(section) {
        section.classList.remove("active");
    });

    document
        .getElementById(sectionId)
        .classList.add("active");

    refreshAll();
}


// ============================================================
// SHOW / HIDE FORM
// ============================================================

function showPatientForm() {

    let form =
        document.getElementById("patientForm");

    if (form.style.display === "none" ||
        form.style.display === "") {

        form.style.display = "block";
    }
    else {
        form.style.display = "none";
    }
}


// ============================================================
// API HELPER
// ============================================================

async function api(url, options = {}) {

    try {

        let response =
            await fetch(url, options);

        return await response.json();

    }
    catch (error) {

        console.error(error);

        alert(
            "Unable to connect to C++ backend.\n" +
            "Please make sure the C++ server is running."
        );

        return null;
    }
}


// ============================================================
// ADD PATIENT
// ============================================================

async function addPatient() {

    let id =
        document.getElementById("patientID").value;

    let name =
        document.getElementById("patientName").value;

    let age =
        document.getElementById("patientAge").value;

    let gender =
        document.getElementById("patientGender").value;

    let disease =
        document.getElementById("patientDisease").value;

    let priority =
        document.getElementById("patientPriority").value;

    let doctor =
        document.getElementById("patientDoctor").value;


    if (
        id === "" ||
        name === "" ||
        age === "" ||
        gender === "" ||
        disease === "" ||
        priority === "" ||
        doctor === ""
    ) {

        alert("Please fill all patient details.");
        return;
    }


    priority = Number(priority);


    if (priority < 1 || priority > 5) {

        alert("Priority must be between 1 and 5.");
        return;
    }


    let data =
        new URLSearchParams();

    data.append("id", id);
    data.append("name", name);
    data.append("age", age);
    data.append("gender", gender);
    data.append("disease", disease);
    data.append("priority", priority);
    data.append("doctor", doctor);


    let result =
        await api(
            "/api/register",
            {
                method: "POST",
                headers: {
                    "Content-Type":
                        "application/x-www-form-urlencoded"
                },
                body: data.toString()
            }
        );


    if (!result)
        return;


    if (!result.success) {

        alert(result.message);
        return;
    }


    alert(result.message);

    clearForm();

    await refreshAll();
}


// ============================================================
// CLEAR FORM
// ============================================================

function clearForm() {

    document.getElementById("patientID").value = "";
    document.getElementById("patientName").value = "";
    document.getElementById("patientAge").value = "";
    document.getElementById("patientGender").value = "";
    document.getElementById("patientDisease").value = "";
    document.getElementById("patientPriority").value = "";
    document.getElementById("patientDoctor").value = "";
}


// ============================================================
// LOAD PATIENTS
// ============================================================

async function loadPatients() {

    let result =
        await api("/api/patients");

    if (result) {

        patients = result;

        displayPatients();
    }
}


// ============================================================
// DISPLAY PATIENTS
// ============================================================

function displayPatients() {

    let table =
        document.getElementById("patientTable");

    table.innerHTML = "";


    patients.forEach(function(patient) {

        let row =
            document.createElement("tr");


        row.innerHTML =

            "<td>" + patient.id + "</td>" +

            "<td>" + patient.name + "</td>" +

            "<td>" + patient.age + "</td>" +

            "<td>" + patient.disease + "</td>" +

            "<td>" + patient.priority + "</td>" +

            "<td>" + patient.doctor + "</td>" +

            "<td>" + patient.status + "</td>";


        table.appendChild(row);
    });
}


// ============================================================
// EMERGENCY QUEUE
// ============================================================

async function loadEmergencyQueue() {

    let result =
        await api("/api/emergency");

    if (!result)
        return;


    let table =
        document.getElementById("emergencyTable");

    table.innerHTML = "";


    result.forEach(function(patient, index) {

        let row =
            document.createElement("tr");


        row.innerHTML =

            "<td>" + (index + 1) + "</td>" +

            "<td>" + patient.id + "</td>" +

            "<td>" + patient.name + "</td>" +

            "<td>" + patient.priority + "</td>" +

            "<td>" + patient.disease + "</td>" +

            "<td>" + patient.doctor + "</td>";


        table.appendChild(row);
    });
}


// ============================================================
// NORMAL QUEUE
// ============================================================

async function loadNormalQueue() {

    let result =
        await api("/api/normal");

    if (!result)
        return;


    let table =
        document.getElementById("normalTable");

    table.innerHTML = "";


    result.forEach(function(patient, index) {

        let row =
            document.createElement("tr");


        row.innerHTML =

            "<td>" + (index + 1) + "</td>" +

            "<td>" + patient.id + "</td>" +

            "<td>" + patient.name + "</td>" +

            "<td>" + patient.disease + "</td>" +

            "<td>" + patient.doctor + "</td>";


        table.appendChild(row);
    });
}


// ============================================================
// TREAT EMERGENCY
// ============================================================

async function treatEmergencyPatient() {

    let result =
        await api(
            "/api/treat-emergency",
            {
                method: "POST"
            }
        );


    if (!result)
        return;


    alert(result.message);

    await refreshAll();
}


// ============================================================
// TREAT NORMAL
// ============================================================

async function treatNormalPatient() {

    let result =
        await api(
            "/api/treat-normal",
            {
                method: "POST"
            }
        );


    if (!result)
        return;


    alert(result.message);

    await refreshAll();
}


// ============================================================
// SEARCH PATIENT
// ============================================================

async function searchPatient() {

    let id =
        prompt("Enter Patient ID to search:");

    if (id === null ||
        id === "") {

        return;
    }


    let result =
        await api(
            "/api/search?id=" +
            encodeURIComponent(id)
        );


    if (!result)
        return;


    if (!result.found) {

        alert("Patient not found.");
        return;
    }


    let patient =
        result.patient;


    alert(

        "PATIENT FOUND\n\n" +

        "Patient ID: " +
        patient.id + "\n" +

        "Name: " +
        patient.name + "\n" +

        "Age: " +
        patient.age + "\n" +

        "Gender: " +
        patient.gender + "\n" +

        "Disease: " +
        patient.disease + "\n" +

        "Priority: " +
        patient.priority + "\n" +

        "Doctor: " +
        patient.doctor + "\n" +

        "Status: " +
        patient.status
    );
}


// ============================================================
// DISCHARGE
// ============================================================

async function dischargePatient() {

    let id =
        prompt("Enter Patient ID to discharge:");

    if (id === null ||
        id === "") {

        return;
    }


    let data =
        new URLSearchParams();

    data.append("id", id);


    let result =
        await api(
            "/api/discharge",
            {
                method: "POST",
                headers: {
                    "Content-Type":
                        "application/x-www-form-urlencoded"
                },
                body: data.toString()
            }
        );


    if (!result)
        return;


    alert(result.message);

    await refreshAll();
}


// ============================================================
// DELETE PATIENT
// ============================================================

async function deletePatient() {

    let id =
        prompt("Enter Patient ID to delete:");

    if (id === null ||
        id === "") {

        return;
    }


    let confirmDelete =
        confirm(
            "Are you sure you want to delete patient " +
            id + "?"
        );


    if (!confirmDelete)
        return;


    let data =
        new URLSearchParams();

    data.append("id", id);


    let result =
        await api(
            "/api/delete",
            {
                method: "POST",
                headers: {
                    "Content-Type":
                        "application/x-www-form-urlencoded"
                },
                body: data.toString()
            }
        );


    if (!result)
        return;


    alert(result.message);

    await refreshAll();
}


// ============================================================
// SORT BY PRIORITY
// ============================================================

async function sortByPriority() {

    let result =
        await api(
            "/api/sort-priority",
            {
                method: "POST"
            }
        );


    if (!result)
        return;


    patients =
        result.patients || patients;

    displayPatients();

    alert("Patients sorted by priority.");
}


// ============================================================
// SORT BY NAME
// ============================================================

async function sortByName() {

    let result =
        await api(
            "/api/sort-name",
            {
                method: "POST"
            }
        );


    if (!result)
        return;


    patients =
        result.patients || patients;

    displayPatients();

    alert("Patients sorted by name.");
}


// ============================================================
// HISTORY
// ============================================================

async function loadHistory() {

    let result =
        await api("/api/history");

    if (!result)
        return;


    let history =
        document.getElementById("historyList");

    history.innerHTML = "";


    if (result.length === 0) {

        history.innerHTML =
            "<p>No treatment history available.</p>";

        return;
    }


    result.forEach(function(record) {

        let item =
            document.createElement("p");

        item.textContent =
            record;

        history.appendChild(item);
    });
}


// ============================================================
// DASHBOARD
// ============================================================

async function updateDashboard() {

    let result =
        await api("/api/stats");

    if (!result)
        return;


    document.getElementById("totalPatients")
        .textContent = result.total;


    document.getElementById("emergencyPatients")
        .textContent = result.emergency;


    document.getElementById("normalPatients")
        .textContent = result.normal;


    document.getElementById("treatedPatients")
        .textContent = result.treated;


    document.getElementById("dischargedPatients")
        .textContent = result.discharged;


    document.getElementById("criticalPatients")
        .textContent = result.critical;
}


// ============================================================
// REFRESH EVERYTHING
// ============================================================

async function refreshAll() {

    await loadPatients();

    await loadEmergencyQueue();

    await loadNormalQueue();

    await loadHistory();

    await updateDashboard();
}


// ============================================================
// INITIALIZE
// ============================================================

document.addEventListener(
    "DOMContentLoaded",
    function() {

        document
            .getElementById("patientForm")
            .style.display = "none";

        refreshAll();
    }
);