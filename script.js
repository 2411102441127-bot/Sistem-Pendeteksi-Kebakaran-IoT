import { initializeApp } from "https://www.gstatic.com/firebasejs/13.4.0/firebase-app.js";

import {
    getDatabase,
    ref,
    onValue
} from "https://www.gstatic.com/firebasejs/13.4.0/firebase-database.js";

// 1. KONFIGURASI FIREBASE
const firebaseConfig = {
    apiKey: "AIzaSyABh0N7tsFZpkRPHyI_VsNveQ9_nHqH2oI",
    authDomain: "kebakaran-70008.firebaseapp.com",
    databaseURL: "https://kebakaran-70008-default-rtdb.firebaseio.com",
    projectId: "kebakaran-70008",
    storageBucket: "kebakaran-70008.firebasestorage.app",
    messagingSenderId: "774301065620",
    appId: "1:774301065620:web:d7192315031698ab1bef81"
};

// 2. HUBUNGKAN FIREBASE
const app = initializeApp(firebaseConfig);
const db = getDatabase(app);

// 3. AMBIL ELEMEN WEBSITE
const connection = document.getElementById("connection");
const databaseStatus = document.getElementById("databaseStatus");

const fireCard = document.getElementById("fireCard");
const fireStatus = document.getElementById("fireStatus");
const fireDescription = document.getElementById("fireDescription");

const smokeStatus = document.getElementById("smokeStatus");
const smokeDescription = document.getElementById("smokeDescription");

const flameStatus = document.getElementById("flameStatus");
const flameDescription = document.getElementById("flameDescription");

const lastUpdate = document.getElementById("lastUpdate");

// 4. CEK KONEKSI DATABASE
const connectionRef = ref(db, ".info/connected");

onValue(connectionRef, (snapshot) => {
    if (snapshot.val() === true) {
        connection.textContent = "● Terhubung";
        databaseStatus.textContent = "Online";
        connection.style.background = "#15803d";
    } else {
        connection.textContent = "● Terputus";
        databaseStatus.textContent = "Offline";
        connection.style.background = "#b91c1c";
    }
});

// 5. MEMBACA DATA SENSOR DARI FIREBASE
const sensorRef = ref(db, "monitoring/sensor_api");

onValue(sensorRef, (snapshot) => {

    const data = snapshot.val();

    if (data === null) {
        fireStatus.textContent = "Menunggu Data";
        fireDescription.textContent =
            "Data sensor belum tersedia di Firebase.";

        smokeStatus.textContent = "--";
        flameStatus.textContent = "--";

        fireCard.className = "status-card";
        lastUpdate.textContent = "--";
        return;
    }

    // Membaca nilai digital sensor
    const gas = Number(data.gas);
    const api = Number(data.api);

    // Pastikan data valid
    if (![0, 1].includes(gas) || ![0, 1].includes(api)) {
        fireStatus.textContent = "Data Tidak Valid";
        fireDescription.textContent =
            "Periksa format data sensor ESP8266.";

        fireCard.className = "status-card";
        return;
    }

    // 0 = sensor mendeteksi bahaya
    // 1 = kondisi aman
    const gasTerdeteksi = gas === 0;
    const apiTerdeteksi = api === 0;

    // TAMPILAN SENSOR GAS
    if (gasTerdeteksi) {
        smokeStatus.textContent = "TERDETEKSI";
        smokeDescription.textContent = "Gas terdeteksi!";
        smokeStatus.style.color = "#dc2626";
    } else {
        smokeStatus.textContent = "AMAN";
        smokeDescription.textContent = "Tidak ada gas.";
        smokeStatus.style.color = "#16a34a";
    }

    // TAMPILAN FLAME SENSOR
    if (apiTerdeteksi) {
        flameStatus.textContent = "TERDETEKSI";
        flameDescription.textContent = "Api terdeteksi!";
        flameStatus.style.color = "#dc2626";
    } else {
        flameStatus.textContent = "AMAN";
        flameDescription.textContent = "Tidak ada api.";
        flameStatus.style.color = "#16a34a";
    }

    // STATUS KESELURUHAN
    if (gasTerdeteksi || apiTerdeteksi) {

        fireStatus.textContent = "BAHAYA!";
        fireDescription.textContent =
            "Terdeteksi gas atau api. Segera lakukan pemeriksaan.";

        fireCard.className = "status-card danger";

    } else {

        fireStatus.textContent = "AMAN";
        fireDescription.textContent =
            "Tidak terdeteksi gas maupun api.";

        fireCard.className = "status-card safe";
    }

    // WAKTU PEMBARUAN
    lastUpdate.textContent =
        new Date().toLocaleTimeString("id-ID");

}, (error) => {

    connection.textContent = "Gagal membaca data";
    databaseStatus.textContent = "Error";

    console.error("Firebase Error:", error);
});
