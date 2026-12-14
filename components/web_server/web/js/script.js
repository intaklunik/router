const root =  require("info_pb");

const sections = document.querySelectorAll(".section");
const refreshButtons = document.querySelectorAll(".refresh-button");
const newButtons = document.querySelectorAll(".new-button");
const deleteButtons = document.querySelectorAll(".delete-button");
const editableTables = document.querySelectorAll(".editable tbody");
const addForms = document.querySelectorAll(".add-form");

const tableConfigs = {
    tableDevices: {
        uri: '/tableDevices',
        msgType: root.TableDevices,
        getRecords: msg => msg.getDevicesList(),
        recordType: [
            { value: device => device.getName(), formatter: "name" },
            { value: device => device.getMac(), formatter: "macAddress" },
            { value: device => device.getIp4(), formatter: "ipAddress" },
        ],
    },
    tableStaticIP: {
        uri: '/tableStaticIP',
        msgType: root.TableStaticIP,
        getRecords: msg => msg.getRecordsList(),
        recordType: [
            { value: record => record.getMac(), formatter: "macAddress" },
            { value: record => record.getIp4(), formatter: "ipAddress" },
        ],
        newRecord: {
            msgCreate: () => new root.StaticIPRecord(),
            fields: [
                { setData: (msg, data) => msg.setMac(data.get('mac')) },
                { setData: (msg, data) => msg.setIp4(data.get('ip4')) }
            ]
        },
    },
    tableStaticDNS: {
        uri: '/tableStaticDNS',
        msgType: root.TableStaticDNS,
        getRecords: msg => msg.getRecordsList(),
        recordType: [
            { value: record => record.getDomain(), formatter: "name" },
            { value: record => record.getIp4(), formatter: "ipAddress" },
        ],
        newRecord: {
            msgCreate: () => new root.StaticDNSRecord(),
            fields: [
                { setData: (msg, data) => msg.setDomain(data.get('Domain Name')) },
                { setData: (msg, data) => msg.setIp4(data.get('ip4')) }
            ]
        },
    },
    tableBlacklistDNS: {
        uri: '/tableBlacklistDNS',
        msgType: root.TableBlacklistDNS,
        getRecords: msg => msg.getRecordsList(),
        recordType: [
            { value: record => record.getDomain(), formatter: "name" },
        ],
        newRecord: {
            msgCreate: () => new root.BlacklistDNSRecord(),
            fields: [
                { setData: (msg, data) => msg.setDomain(data.get('Domain Name')) },
            ]
        },
    },
};

sections.forEach((section, index) => {
    const infoBlock = section.nextElementSibling;
    const table = infoBlock.querySelector("table");
    table.dataset.index = index;

    section.addEventListener("click", () => {    
        infoBlock.classList.toggle("shown");
        if (infoBlock.classList.contains("shown")) {
            updateTable(table);
        } 
    });
}
);

const fieldFormatters = {
    ipAddress: (ip) => ip.join("."),
    macAddress: (mac) => mac.map(b => b.toString(16).padStart(2, "0")).join(":"),
    name: (v) => v,
};

function formatField(fieldName, value) {
    const formatter = fieldFormatters[fieldName];
    return formatter ? formatter(value) : value;
}

async function updateTable(table) {
    const tableConfig = tableConfigs[table.id];
    const tbody = table.querySelector("tbody");
    
    const response = await fetch(tableConfig.uri);
    if (!response.ok) {
        throw new Error(`HTTP error: ${response.status}`);
    }

    const arrayBuffer = await response.arrayBuffer();
    const bytes = new Uint8Array(arrayBuffer);
    const message = tableConfig.msgType.deserializeBinary(bytes);

    const records = tableConfig.getRecords(message);

    tbody.innerHTML = "";
    records.forEach(record => {
        const row = document.createElement("tr");
        tableConfig.recordType.forEach(col => {
            const td = document.createElement("td");
            td.textContent = formatField(col.formatter, col.value(record));
            row.appendChild(td);
        });
        tbody.appendChild(row);
    });
}

newButtons.forEach(newButton => {
    const addForm = newButton.closest(".info-block").querySelector(".add-form");
    newButton.addEventListener("click", () => {
        addForm.classList.toggle("shown");
    });
});

deleteButtons.forEach(deleteButton => {
    const table = deleteButton.closest(".info-block").querySelector("table");
    deleteButton.addEventListener("click", (e) => {
        const selectedRows = table.querySelectorAll("tr.selected");
        selectedRows.forEach(selectedRow => {
          //  tables[table.id].splice(selectedRow.rowIndex - 1, 1);
        });
        updateTable(table);
    })
});

refreshButtons.forEach(refreshButton => {
    const table = refreshButton.closest(".info-block").querySelector("table");
    refreshButton.addEventListener("click", () => updateTable(table));
}); 
    
addForms.forEach(form => {
    const table = form.closest(".info-block").querySelector("table");
    const tableConfig = tableConfigs[table.id];
    form.addEventListener("submit", (e) => {
        e.preventDefault();
        const data = new FormData(e.currentTarget);
        const msg = tableConfig.newRecord.msgCreate();
        tableConfig.newRecord.fields.forEach(field => field.setData(msg, data));
        fetch(tableConfig.uri, {
            method: 'POST',
            headers: { 'Content-Type': 'application/octet-stream' },
            body: msg.serializeBinary()
        }).then(response => console.log("done"));
        updateTable(table, 1);
        e.currentTarget.reset();
    });

    form.addEventListener("reset", () => form.classList.toggle("shown"));
});

editableTables.forEach(editableTable => editableTable.addEventListener("click", (e) => {
        const row = e.target.closest("tr");
        console.log(e.target);
        if (!row) return;
        row.classList.toggle("selected");
    })
);