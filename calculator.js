document.getElementById('calculatorForm').addEventListener('submit', function(e) {
    e.preventDefault();

    const choice = parseInt(document.querySelector('input[name="mode"]:checked').value, 10);
    const expression = document.getElementById('expression').value.trim();

    document.getElementById('output').classList.add('hidden');
    document.getElementById('error').classList.add('hidden');

    if (!expression) {
        showError('Please enter an infix expression.');
        return;
    }

    const payload = {
        mode: choice,
        expression: expression
    };

    fetch('http://localhost:8888/api/calculate', {
        method: 'POST',
        headers: {
            'Content-Type': 'application/json'
        },
        body: JSON.stringify(payload)
    })
    .then(response => response.json())
    .then(data => {
        if (data.success) {
            displayResults(data.mode, data.infix, data.converted, data.result);
        } else {
            showError('✗ Error: ' + (data.error || 'Unknown error'));
        }
    })
    .catch(err => {
        showError('✗ Error: Cannot connect to server. Make sure server is running on port 8888.');
        console.error(err);
    });
});

function displayResults(mode, infix, converted, result) {
    document.getElementById('resultMode').textContent = mode;
    document.getElementById('resultInfix').textContent = infix;
    document.getElementById('resultConverted').textContent = converted;
    document.getElementById('resultValue').textContent = result;

    document.getElementById('output').classList.remove('hidden');
    document.getElementById('error').classList.add('hidden');
}

function showError(message) {
    document.getElementById('error').textContent = message;
    document.getElementById('error').classList.remove('hidden');
}

function clearResults() {
    document.getElementById('calculatorForm').reset();
    document.getElementById('output').classList.add('hidden');
    document.getElementById('error').classList.add('hidden');
    document.getElementById('expression').focus();
}
