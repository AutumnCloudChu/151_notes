#ifndef CIRCLE_H_
#define CIRCLE_H_

class Circle {
/* user methods (and attributes)*/
	public:
		Circle();
		Circle(float radius);
		~Circle();
		void move(float dx, float dy);
		void zoom(float scale);
		float area();
/* implementation attributes (and methods) */
	private:
		float x, y;
		float r;
};

#endif  // CIRCLE_H_
