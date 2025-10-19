from flask import Flask, render_template, request, redirect, url_for, flash, session
from flask_sqlalchemy import SQLAlchemy
from flask_login import LoginManager, UserMixin, login_user, login_required, logout_user, current_user
from werkzeug.security import generate_password_hash, check_password_hash
from datetime import datetime
import os

app = Flask(__name__)
app.config['SECRET_KEY'] = 'your-secret-key-here'
app.config['SQLALCHEMY_DATABASE_URI'] = 'mysql://root:@localhost/bms'
app.config['SQLALCHEMY_TRACK_MODIFICATIONS'] = False

db = SQLAlchemy(app)
login_manager = LoginManager()
login_manager.init_app(app)
login_manager.login_view = 'login'

# Models
class User(UserMixin, db.Model):
    __tablename__ = 'users'
    id = db.Column(db.Integer, primary_key=True)
    username = db.Column(db.String(50), unique=True, nullable=False)
    password = db.Column(db.String(255), nullable=False)
    email = db.Column(db.String(100), unique=True, nullable=False)
    role = db.Column(db.String(20), nullable=False)

class Donor(db.Model):
    __tablename__ = 'donors'
    id = db.Column(db.Integer, primary_key=True)
    first_name = db.Column(db.String(50), nullable=False)
    last_name = db.Column(db.String(50), nullable=False)
    age = db.Column(db.Integer, nullable=False)
    gender = db.Column(db.String(10), nullable=False)
    blood_group = db.Column(db.String(5), nullable=False)
    contact_number = db.Column(db.String(15), nullable=False)
    email = db.Column(db.String(100))
    address = db.Column(db.Text, nullable=False)
    last_donation_date = db.Column(db.Date)
    medical_history = db.Column(db.Text)

class BloodInventory(db.Model):
    __tablename__ = 'blood_inventory'
    id = db.Column(db.Integer, primary_key=True)
    blood_group = db.Column(db.String(5), nullable=False)
    units = db.Column(db.Integer, nullable=False)
    expiry_date = db.Column(db.Date, nullable=False)
    status = db.Column(db.String(20), default='Available')
    donor_id = db.Column(db.Integer, db.ForeignKey('donors.id'))
    created_at = db.Column(db.DateTime, default=datetime.utcnow)

@login_manager.user_loader
def load_user(user_id):
    return User.query.get(int(user_id))

# Routes
@app.route('/')
def index():
    return render_template('index.html')

@app.route('/login', methods=['GET', 'POST'])
def login():
    if request.method == 'POST':
        username = request.form.get('username')
        password = request.form.get('password')
        user = User.query.filter_by(username=username).first()
        
        if user and check_password_hash(user.password, password):
            login_user(user)
            return redirect(url_for('dashboard'))
        flash('Invalid username or password')
    return render_template('login.html')

@app.route('/register', methods=['GET', 'POST'])
def register():
    if request.method == 'POST':
        username = request.form.get('username')
        password = request.form.get('password')
        email = request.form.get('email')
        
        if User.query.filter_by(username=username).first():
            flash('Username already exists')
            return redirect(url_for('register'))
            
        new_user = User(
            username=username,
            password=generate_password_hash(password),
            email=email,
            role='staff'
        )
        db.session.add(new_user)
        db.session.commit()
        flash('Registration successful')
        return redirect(url_for('login'))
    return render_template('register.html')

@app.route('/dashboard')
@login_required
def dashboard():
    donors = Donor.query.all()
    inventory = BloodInventory.query.all()
    out_of_stock = [bg for bg in ['A+', 'A-', 'B+', 'B-', 'AB+', 'AB-', 'O+', 'O-'] if not any(item.blood_group == bg and item.status == 'Available' and item.units > 0 for item in inventory)]
    today = datetime.today().date()
    today_donations = [donor for donor in donors if donor.last_donation_date and donor.last_donation_date == today]
    return render_template('dashboard.html', donors=donors, inventory=inventory, out_of_stock=out_of_stock, today_donations=today_donations)

@app.route('/donor/register', methods=['GET', 'POST'])
@login_required
def donor_register():
    if request.method == 'POST':
        new_donor = Donor(
            first_name=request.form.get('first_name'),
            last_name=request.form.get('last_name'),
            age=request.form.get('age'),
            gender=request.form.get('gender'),
            blood_group=request.form.get('blood_group'),
            contact_number=request.form.get('contact_number'),
            email=request.form.get('email'),
            address=request.form.get('address'),
            medical_history=request.form.get('medical_history')
        )
        db.session.add(new_donor)
        db.session.commit()

        # Add blood inventory for this donor
        units = int(request.form.get('units'))
        expiry_date = request.form.get('expiry_date')
        new_inventory = BloodInventory(
            blood_group=new_donor.blood_group,
            units=units,
            expiry_date=expiry_date,
            status='Available',
            donor_id=new_donor.id
        )
        db.session.add(new_inventory)
        db.session.commit()
        flash('Donor registered successfully and blood units added to inventory')
        return redirect(url_for('donor_list'))
    return render_template('donor_register.html')

@app.route('/donor/list')
@login_required
def donor_list():
    donors = Donor.query.all()
    return render_template('donor_list.html', donors=donors)

@app.route('/blood/inventory')
@login_required
def blood_inventory():
    inventory = BloodInventory.query.all()
    return render_template('blood_inventory.html', inventory=inventory)

@app.route('/blood/out-of-stock')
@login_required
def out_of_stock():
    inventory = BloodInventory.query.all()
    return render_template('out_of_stock.html', inventory=inventory)

@app.route('/donor/view/<int:donor_id>')
@login_required
def donor_view(donor_id):
    donor = Donor.query.get_or_404(donor_id)
    return render_template('donor_view.html', donor=donor)

@app.route('/donor/edit/<int:donor_id>', methods=['GET', 'POST'])
@login_required
def donor_edit(donor_id):
    donor = Donor.query.get_or_404(donor_id)
    if request.method == 'POST':
        donor.first_name = request.form.get('first_name')
        donor.last_name = request.form.get('last_name')
        donor.age = request.form.get('age')
        donor.gender = request.form.get('gender')
        donor.blood_group = request.form.get('blood_group')
        donor.contact_number = request.form.get('contact_number')
        donor.email = request.form.get('email')
        donor.address = request.form.get('address')
        donor.medical_history = request.form.get('medical_history')
        db.session.commit()
        flash('Donor updated successfully')
        return redirect(url_for('donor_list'))
    return render_template('donor_edit.html', donor=donor)

@app.route('/logout')
@login_required
def logout():
    logout_user()
    return redirect(url_for('index'))

@app.route('/blood/inventory/add', methods=['GET', 'POST'])
@login_required
def add_blood_stock():
    donors = Donor.query.all()
    if request.method == 'POST':
        blood_group = request.form.get('blood_group')
        units = int(request.form.get('units'))
        expiry_date = request.form.get('expiry_date')
        status = request.form.get('status')
        donor_id = request.form.get('donor_id') or None
        new_stock = BloodInventory(
            blood_group=blood_group,
            units=units,
            expiry_date=expiry_date,
            status=status,
            donor_id=donor_id
        )
        db.session.add(new_stock)
        db.session.commit()
        flash('Blood stock added successfully')
        return redirect(url_for('blood_inventory'))
    return render_template('add_blood_stock.html', donors=donors)

@app.route('/blood/request', methods=['GET', 'POST'])
@login_required
def request_blood():
    blood_group = request.args.get('blood_group', '')
    if request.method == 'POST':
        # Here you would save the request to the database if desired
        flash('Blood request submitted successfully!')
        return redirect(url_for('out_of_stock'))
    return render_template('request_blood.html', blood_group=blood_group)

if __name__ == '__main__':
    with app.app_context():
        db.create_all()
    app.run(debug=True) 