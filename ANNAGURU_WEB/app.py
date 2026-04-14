from flask import Flask, request, jsonify

app = Flask(__name__)
@app.route('/detect', methods=['POST']))
def detect():
    file = request.files['image']

    # Dummy AI logic (temporary)
    filename = file.filename.lower()

    if "egg" in filename:
        ingredient = "egg"
        recipe = "🍳 Omelette"
    elif "rice" in filename:
        ingredient = "rice"
        recipe = "🍚 Fried Rice"
    else:
        ingredient = "unknown"
        recipe = "❌ No recipe found"

    return jsonify({
        "ingredient": ingredient,
        "recipe": recipe
    })

if __name__ == '__main__':
    app.run(debug=True)