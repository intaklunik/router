const root =  require("./info_pb.js"); //await protobuf.load("info.proto");

const sections = document.querySelectorAll(".section");
const refreshButtons = document.querySelectorAll(".refresh-button");
const newButtons = document.querySelectorAll(".new-button");
const deleteButtons = document.querySelectorAll(".delete-button");
const editableTables = document.querySelectorAll(".editable tbody");
const addForms = document.querySelectorAll(".add-form");

const tableConfigs = {};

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

async function updateTable(table)
{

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