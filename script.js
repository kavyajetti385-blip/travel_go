const PRICE = 850;

let selectedSeats = [];
let currentBus = null;
let booking = null;

const buses = [
    {
        id: 1,
        name: "TravelGo Premium AC",
        type: "Volvo Multi-Axle AC",
        departure: "06:30 AM",
        arrival: "02:30 PM",
        duration: "8 Hours",
        price: 850,
        booked: [2, 3, 8, 12, 17, 21, 26, 31, 36, 39]
    },
    {
        id: 2,
        name: "TravelGo Luxury Sleeper",
        type: "Luxury AC Sleeper",
        departure: "09:00 PM",
        arrival: "06:00 AM",
        duration: "9 Hours",
        price: 1100,
        booked: [1, 5, 9, 14, 18, 22, 29, 33]
    },
    {
        id: 3,
        name: "TravelGo Express",
        type: "Non-AC Seater",
        departure: "11:30 AM",
        arrival: "07:30 PM",
        duration: "8 Hours",
        price: 650,
        booked: [4, 7, 11, 16, 20, 24, 30, 35]
    }
];

// Set minimum journey date
const dateInput = document.getElementById("journeyDate");

const today = new Date();
const localToday = new Date(
    today.getTime() - today.getTimezoneOffset() * 60000
).toISOString().split("T")[0];

dateInput.min = localToday;
dateInput.value = localToday;

// Navigation
function showPage(pageId) {
    document.querySelectorAll(".section").forEach(section => {
        section.classList.add("hidden");
    });

    document.getElementById(pageId).classList.remove("hidden");

    document.getElementById(pageId).scrollIntoView({
        behavior: "smooth",
        block: "start"
    });
}

function showHome() {
    document.getElementById("busSection").classList.add("hidden");
    window.scrollTo({ top: 0, behavior: "smooth" });
}

function showBuses() {
    showPage("busSection");
}

function showSeats() {
    showPage("seatSection");
}

// Search buses
function searchBuses() {

    const from = document.getElementById("fromCity").value.trim();
    const to = document.getElementById("toCity").value.trim();
    const date = dateInput.value;

    if (!from || !to || !date) {
        alert("Please enter all journey details.");
        return;
    }

    if (from.toLowerCase() === to.toLowerCase()) {
        alert("Source and destination cannot be the same.");
        return;
    }

    if (date < localToday) {
        alert("Please select a valid journey date.");
        return;
    }

    document.getElementById("routeText").textContent =
        from + " → " + to + " | " + date;

    displayBuses();
    showPage("busSection");
}

// Display buses
function displayBuses() {

    const busList = document.getElementById("busList");
    busList.innerHTML = "";

    buses.forEach(bus => {

        const card = document.createElement("div");
        card.className = "bus-option";

        card.innerHTML = `
            <div>
                <h3>🚌 ${bus.name}</h3>
                <p>${bus.type}</p>
                <small>⭐ 4.5 | Comfortable Travel</small>
            </div>

            <div>
                <strong>${bus.departure}</strong>
                <p>Departure</p>
            </div>

            <div>
                <strong>${bus.arrival}</strong>
                <p>Arrival · ${bus.duration}</p>
            </div>

            <div>
                <strong class="fare">₹${bus.price}</strong>
                <p>Per seat</p>
                <button onclick="chooseBus(${bus.id})">
                    View Seats
                </button>
            </div>
        `;

        busList.appendChild(card);
    });
}

// Select bus
function chooseBus(id) {

    currentBus = buses.find(bus => bus.id === id);
    selectedSeats = [];

    document.getElementById("selectedBusInfo").textContent =
        currentBus.name + " | " + currentBus.type;

    document.getElementById("seatPrice").textContent =
        "₹" + currentBus.price;

    createSeats();
    updateSummary();

    showPage("seatSection");
}

// Create 40 seats
function createSeats() {

    const grid = document.getElementById("seatGrid");
    grid.innerHTML = "";

    for (let i = 1; i <= 40; i++) {

        const seat = document.createElement("button");

        seat.className = "seat";
        seat.textContent = i;
        seat.dataset.number = i;

        if (currentBus.booked.includes(i)) {
            seat.disabled = true;
        }

        seat.onclick = () => toggleSeat(i, seat);

        grid.appendChild(seat);

        if (i % 4 === 2) {
            const gap = document.createElement("div");
            gap.className = "seat-gap";
            grid.appendChild(gap);
        }
    }
}

// Seat selection
function toggleSeat(number, seat) {

    if (seat.disabled) return;

    if (selectedSeats.includes(number)) {

        selectedSeats = selectedSeats.filter(
            n => n !== number
        );

        seat.classList.remove("selected");

    } else {

        if (selectedSeats.length >= 6) {
            alert("Maximum 6 seats can be selected.");
            return;
        }

        selectedSeats.push(number);
        seat.classList.add("selected");
    }

    updateSummary();
}

// Update booking summary
function updateSummary() {

    const count = selectedSeats.length;
    const total = count * currentBus.price;

    document.getElementById("seatCount").textContent = count;

    document.getElementById("seatTotal").textContent =
        "₹" + total;

    document.getElementById("seatNames").textContent =
        count === 0
            ? "No seats selected"
            : selectedSeats.map(n => "Seat " + n).join(", ");
}

// Passenger page
function goPassenger() {

    if (selectedSeats.length === 0) {
        alert("Please select at least one seat.");
        return;
    }

    document.getElementById("passengerSeats").textContent =
        selectedSeats.join(", ");

    document.getElementById("passengerTotal").textContent =
        "₹" + selectedSeats.length * currentBus.price;

    showPage("passengerSection");
}

// Confirm booking
function confirmBooking() {

    const name = document.getElementById("passengerName").value.trim();
    const phone = document.getElementById("passengerPhone").value.trim();
    const email = document.getElementById("passengerEmail").value.trim();

    if (!name || !phone || !email) {
        alert("Please fill all passenger details.");
        return;
    }

    if (!/^[6-9]\d{9}$/.test(phone)) {
        alert("Enter a valid 10-digit mobile number.");
        return;
    }

    if (!/^[^\s@]+@[^\s@]+\.[^\s@]+$/.test(email)) {
        alert("Enter a valid email address.");
        return;
    }

    booking = {
        name,
        phone,
        email,
        seats: [...selectedSeats],
        bus: currentBus.name,
        route:
            document.getElementById("fromCity").value +
            " → " +
            document.getElementById("toCity").value,
        date: dateInput.value,
        total: selectedSeats.length * currentBus.price,
        id: "TG" + Date.now().toString().slice(-8)
    };

    selectedSeats.forEach(number => {
        currentBus.booked.push(number);
    });

    showTicket();
}

// Generate ticket
function showTicket() {

    const ticket = document.getElementById("ticketDetails");

    ticket.innerHTML = `
        <strong>Booking ID:</strong> ${booking.id}<br>
        <strong>Passenger:</strong> ${escapeHTML(booking.name)}<br>
        <strong>Mobile:</strong> ${escapeHTML(booking.phone)}<br>
        <strong>Email:</strong> ${escapeHTML(booking.email)}<br>
        <strong>Bus:</strong> ${escapeHTML(booking.bus)}<br>
        <strong>Route:</strong> ${escapeHTML(booking.route)}<br>
        <strong>Journey Date:</strong> ${escapeHTML(booking.date)}<br>
        <strong>Seats:</strong> ${booking.seats.join(", ")}<br>
        <strong>Total Amount:</strong> ₹${booking.total}
    `;

    showPage("confirmationSection");
}

// Safe text display
function escapeHTML(value) {

    return String(value).replace(/[&<>"']/g, character => ({
        "&": "&amp;",
        "<": "&lt;",
        ">": "&gt;",
        '"': "&quot;",
        "'": "&#39;"
    })[character]);
}

// New booking
function newBooking() {

    selectedSeats = [];
    currentBus = null;
    booking = null;

    document.getElementById("passengerName").value = "";
    document.getElementById("passengerPhone").value = "";
    document.getElementById("passengerEmail").value = "";

    document.querySelectorAll(".section").forEach(section => {
        section.classList.add("hidden");
    });

    window.scrollTo({
        top: 0,
        behavior: "smooth"
    });
}